#include "Game/Application.hpp"
#include "Game/GameLoop.hpp"
#include "Visualization/GameRanderer.hpp"
#include "Controllers/PlayerController.hpp"
#include "Levels/RandomLevelGenerator.hpp"
#include "Levels/EndlessLevelGenerator.hpp"
#include "Levels/FixedLevelGenerator.hpp"
#include "Game/Game.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <optional>
#include <cstdio>

const std::string SAVE_FILE = "saves/save.txt";

Application::Application() : inputHandler(keyBindings) {
    keyBindings.loadFromFile("config/controls.txt");
}

void Application::run() {
    while (true) {
        drawMenu();
        inputHandler.clearInputBuffer();
        int choice = inputHandler.readKey();

        try {
            DifficultyConfig difficultyConfig;

            if (choice >= '1' && choice <= '3') {
                auto difficulty = chooseDifficulty();

                if (!difficulty) continue;

                difficultyConfig = DifficultyConfig(*difficulty);
            }

            switch (choice) {
                case '1': {
                    FixedLevelGenerator generator("config/levels.txt");
                    auto paths = generator.getLevelFiles();
                    runGame(Session{GameMode::Fixed, std::move(paths), std::make_unique<Game<FixedLevelGenerator>>(std::move(generator), difficultyConfig)});
                    break;
                }

                case '2':
                    runGame(Session{GameMode::Random, {},
                        std::make_unique<Game<RandomLevelGenerator<5>>>(RandomLevelGenerator<5>{}, difficultyConfig)});
                    break;

                case '3':
                    runGame(Session{GameMode::Endless, {},
                        std::make_unique<Game<EndlessLevelGenerator>>(EndlessLevelGenerator{}, difficultyConfig)});
                    break;

                case '4':
                    runGame(loadSession());
                    break;

                case '0':
                case EOF:
                    return;

                default:
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "\nОшибка: " << e.what() << "\n";
            std::cout << "Нажмите любую клавишу для возвращения в меню\n";
            inputHandler.clearInputBuffer();
            inputHandler.readKey();
        }
    }
}

std::optional<Application::Session> Application::playLevel(Session& session) {
    IGame& game = *session.game;
    const GameLoop& loop = game.getLoop();

    PlayerController playerController;
    GameRenderer<FileVisualization> renderer(loop.getField(), loop.getMessage(), keyBindings);

    TurnPhase previousPhase = TurnPhase::Finished;
    std::string notification;

    while (loop.getResult() == LevelResult::Running) {
        TurnPhase phase = loop.getPhase();

        if (phase != TurnPhase::PlayerAction && phase != TurnPhase::AbilitySelection) {
            previousPhase = phase;
            game.advance();

            if (phase == TurnPhase::ComputerTurn &&
                loop.getResult() == LevelResult::Running &&
                loop.wasComputerStepVisible()) {

                renderer.render();
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }

            continue;
        }

        if (phase != previousPhase) inputHandler.clearInputBuffer();
        previousPhase = phase;

        if (phase == TurnPhase::AbilitySelection) {
            renderer.drawAbilityMenu(loop.getField().getPlayer());
        } else {
            std::optional<Point> cursorPosition;
            if (playerController.isTargetting()) cursorPosition = playerController.getCursorPosition();
            renderer.render(cursorPosition);
        }
        drawDifficulty(loop);

        if (!notification.empty()) {
            std::cout << "\n" << notification << "\n";
            notification.clear();
        }

        const Command input = inputHandler.getNextCommand();

        if (input.type == Action::Exit) {
            game.requestExit();
            break;
        }

        if (input.type == Action::Save) {
            try {
                saveSession(session);
                notification = "Игра сохранена";
            } catch (const std::exception& e) {
                notification = "Ошибка сохранения: " + std::string(e.what());
            }

            continue;
        }

        if (input.type == Action::Load) {
            try {
                return loadSession();
            } catch (const std::exception& e) {
                notification = "Ошибка загрузки: " + std::string(e.what());
            }

            continue;
        }

        if (phase == TurnPhase::AbilitySelection) {
            game.submitCommand(input);
            continue;
        }

        if (input.type == Action::CycleRenderMode) {
            renderer.cycleRenderMode();
            continue;
        }

        const Robot* player = loop.getField().getPlayer();

        if (!player || !player->isAlive()) {
            throw std::logic_error("PlayerAction phase without alive player");
        }

        const Command command = playerController.processCommand(input, *player, loop.getField());
        if (command.type == Action::CursorMove || command.type == Action::None) continue;
        game.submitCommand(command);
    }

    renderer.render();

    if (game.hasNextLevel()) {
        std::cout << "\nУровень " << game.getCurrentLevel() << " пройден!\n";
    } else {
        renderer.drawResult(game.getResult());
    }

    return std::nullopt;
}

void Application::runGame(Session session) {
    while (session.game->getResult() == LevelResult::Running) {
        auto loadedSession = playLevel(session);

        if (loadedSession) {
            session = std::move(*loadedSession);
            continue;
        }

        IGame& game = *session.game;
        if (!game.hasNextLevel()) break;

        std::cout << "\nНажмите любую клавишу для перехода на уровень "
                  << game.getCurrentLevel() + 1 << "\n";

        std::cout << keyBindings.getKeyLabel(KeyAction::Exit)
                  << " - вернуться в меню\n";

        inputHandler.clearInputBuffer();
        if (inputHandler.getNextCommand().type == Action::Exit) {
            game.requestExit();
            break;
        }
        game.startNextLevel();
    }

    if (session.game->getResult() != LevelResult::Exit) {
        std::cout << "\nНажмите любую клавишу для возвращения в меню\n";
        inputHandler.clearInputBuffer();
        inputHandler.readKey();
    }
}

void Application::drawMenu() const {
    std::cout << "\033[2J\033[H";
    std::cout << "===== ROBOT BATTLE GAME =====\n\n";

    if (keyBindings.hasLoadError()) {
        std::cout << "Ошибка загрузки конфигурации управления.\n";
        std::cout << "Используется стандартное управление.\n\n";
    }

    std::cout << "1. Фиксированные уровни\n";
    std::cout << "2. Случайные уровни (5 уровней)\n";
    std::cout << "3. Бесконечный режим\n";
    std::cout << "4. Загрузить игру\n";
    std::cout << "0. Выход\n\n";

    std::cout << "Выберите режим: " << std::flush;
}

void Application::saveSession(const Session& session) {
    SaveState state{session.mode, session.levelFiles, session.game->getState()};
    saveManager.save(state, SAVE_FILE);
}

Application::Session Application::loadSession() {
    SaveState state = saveManager.load(SAVE_FILE);
    Session session{state.mode, state.levelFiles, nullptr};

    switch (state.mode) {
        case GameMode::Fixed:
            session.game = std::make_unique<Game<FixedLevelGenerator>>(FixedLevelGenerator(state.levelFiles), state.game);
            break;

        case GameMode::Random:
            session.game = std::make_unique<Game<RandomLevelGenerator<5>>>(RandomLevelGenerator<5>{}, state.game);
            break;

        case GameMode::Endless:
            session.game = std::make_unique<Game<EndlessLevelGenerator>>(EndlessLevelGenerator{}, state.game);
            break;

        default:
            throw std::invalid_argument("Invalid game mode");
    }

    RandomGenerator::getInstance().getGenerator() = state.game.randomState;
    return session;
}

std::optional<Difficulty> Application::chooseDifficulty() {
    std::cout << "\033[2J\033[H";
    std::cout << "===== ВЫБОР СЛОЖНОСТИ =====\n\n";

    std::cout << "1. Легкая\n";
    std::cout << "2. Обычная\n";
    std::cout << "3. Сложная\n";
    std::cout << "0. Назад\n\n";

    std::cout << "Выберите сложность: " << std::flush;

    inputHandler.clearInputBuffer();

    while (true) {
        int choice = inputHandler.readKey();

        switch (choice) {
            case '1':
                return Difficulty::Easy;

            case '2':
                return Difficulty::Normal;

            case '3':
                return Difficulty::Hard;

            case '0':
            case EOF:
                return std::nullopt;

            default:
                break;
        }
    }
}

void Application::drawDifficulty(const GameLoop& loop) const {
    const auto& config = loop.getDifficultyConfig();

    std::cout << "\nСложность: ";

    switch (config.getDifficulty()) {
        case Difficulty::Easy:
            std::cout << "Легкая";
            break;

        case Difficulty::Normal:
            std::cout << "Обычная";
            break;

        case Difficulty::Hard:
            std::cout << "Сложная";
            break;
    }

    std::cout << "\nМодификаторы: ";
    if (config.getModifiers().empty()) {
        std::cout << "нет\n";
        return;
    }
    std::cout << "\n";

    for (GameModifier modifier : config.getModifiers()) {
        switch (modifier) {
            case GameModifier::SingleAbility:
                std::cout << " - Одна способность за ход";
                if (loop.getPhase() == TurnPhase::PlayerAction &&
                    loop.isPlayerAbilityUsed()) {
                    std::cout << " (уже использована)";
                }
                std::cout << "\n";
                break;

            case GameModifier::RandomStatus:
                std::cout << " - Случайный статус каждый ход\n";
                break;

            case GameModifier::KeepStatuses:
                std::cout << " - Статусы сохраняются между уровнями\n";
                break;

            case GameModifier::NoAbilityUpgrade:
                std::cout << " - Улучшение способностей запрещено\n";
                break;
        }
    }
}