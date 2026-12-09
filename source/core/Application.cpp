#include "core/Application.hpp"
#include "core/GameLoop.hpp"
#include "core/CLIRenderer.hpp"
#include "Controllers/PlayerController.hpp"
#include "Levels/RandomLevelGenerator.hpp"
#include "Levels/EndlessLevelGenerator.hpp"
#include "Levels/FixedLevelGenerator.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <optional>

Application::Application() : inputHandler(keyBindings) {
    keyBindings.loadFromFile("config/controls.txt");
}

void Application::run() {
    FixedLevelGenerator generator("config/levels.txt");

    size_t level = 1;
    GameLoop game(generator.generateLevel(level));

    while (true) {
        LevelResult result = playLevel(game);

        if (result != LevelResult::Victory) break;
        if (!generator.hasLevel(level + 1)) break;

        std::cout << "\nНажмите любую клавишу для перехода на уровень " << level + 1 << "\n";

        inputHandler.clearInputBuffer();
        if (inputHandler.getNextCommand().type == Action::Exit) break;
        game.startNextLevel(generator.generateLevel(level + 1));
        level++;
    }
}

LevelResult Application::playLevel(GameLoop& game) {
    PlayerController playerController;
    CLIRenderer renderer(game.getField(), game.getMessage(), keyBindings);

    TurnPhase previousPhase = TurnPhase::Finished;
    std::string notification;

    while (game.getResult() == LevelResult::Running) {
        TurnPhase phase = game.getPhase();

        if (phase != TurnPhase::PlayerAction && phase != TurnPhase::AbilitySelection) {
            previousPhase = phase;
            game.advance();

            if (phase == TurnPhase::ComputerTurn &&
                game.getResult() == LevelResult::Running &&
                game.wasComputerStepVisible()) {

                renderer.render();
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }

            continue;
        }

        if (phase != previousPhase) inputHandler.clearInputBuffer();
        previousPhase = phase;

        if (phase == TurnPhase::AbilitySelection) {
            renderer.drawAbilityMenu(game.getField().getPlayer());
        } else {
            std::optional<Point> cursorPosition;
            if (playerController.isTargetting()) cursorPosition = playerController.getCursorPosition();
            renderer.render(cursorPosition);
        }

        if (!notification.empty()) {
            std::cout << "\n" << notification << "\n";
            notification.clear();
        }

        const Command input = inputHandler.getNextCommand();

        if (input.type == Action::Exit) {
            game.requestExit();
            break;
        }

        if (input.type == Action::Save || input.type == Action::Load) {
            notification = "pass";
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

        const Robot* player = game.getField().getPlayer();
        if (!player || !player->isAlive()) {
            throw std::logic_error("PlayerAction phase without living player");
        }

        const Command command = playerController.processCommand(input, *player, game.getField());
        if (command.type == Action::CursorMove || command.type == Action::None) continue;
        game.submitCommand(command);
    }

    renderer.render();
    renderer.drawResult(game.getResult());

    return game.getResult();
}