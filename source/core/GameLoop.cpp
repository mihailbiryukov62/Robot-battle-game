#include "core/GameLoop.hpp"
#include "core/RandomGenerator.hpp"
#include "Statuses/StatusCreator.hpp"
#include "Items/ItemCreator.hpp"
#include "Statuses/ItemDrop.hpp"
#include "core/Spawner.hpp"
#include <iostream>
#include <thread>
#include <random>
#include <optional>

namespace {
    constexpr int RESTORING_ENERGY = 2;
    constexpr int VISION_RADIUS = 5;
    constexpr int INTERACT_ENERGY_COST = 3;
    constexpr int MAX_ATTEMTPS = 15;
}

Game::Game(size_t width, size_t height, const LevelConfig& config) :
    keyBindings(),
    inputHandler(keyBindings),
    field(width, height),
    renderer(field, lastMessage, keyBindings)
{
    keyBindings.loadFromFile("config/controls.txt");
    field.generateRandomTerrain();
    Spawner spawner;
    spawner.populate(field, config);
}

LevelResult Game::run() {
    updatePlayerVision();

    while (result == LevelResult::Running) {
        switch (phase) {
            case TurnPhase::RoundStart:
                startRound();
                if (phase == TurnPhase::AbilitySelection)  {
                    inputHandler.clearInputBuffer();
                }
                break;

            case TurnPhase::AbilitySelection: {
                renderer.drawAbilityMenu(field.getPlayer());
                clearMessage();
                const Command command = inputHandler.getNextCommand();

                if (command.type == Action::Exit) {
                    result = LevelResult::Exit;
                    phase = TurnPhase::Finished;
                    break;
                }

                if (command.type == Action::Save || command.type == Action::Load) {
                    setMessage("pass");
                    break;
                }

                processPlayerAbilityChoise(command);
                break;
            }

            case TurnPhase::PlayerTurnStart:
                startPlayerTurn();
                if (phase == TurnPhase::PlayerAction) {
                    inputHandler.clearInputBuffer();
                }
                break;

            case TurnPhase::PlayerAction: {
                renderFrame();
                const Command input = inputHandler.getNextCommand();
                Robot* player = field.getPlayer();
                const Command command = playerController.processCommand(input, *player, field);

                switch (command.type) {
                    case Action::Exit:
                        result = LevelResult::Exit;
                        phase = TurnPhase::Finished;
                        break;

                    case Action::CycleRenderMode:
                        renderer.cycleRenderMode();
                        break;

                    case Action::Save:
                    case Action::Load:
                        setMessage("pass");
                        break;

                    case Action::CursorMove:
                    case Action::None:
                        break;

                    default:
                        processPlayerCommand(command);
                        break;
                }
                break;
            }

            case TurnPhase::PlayerTurnEnd:
                finishPlayerTurn();
                break;

            case TurnPhase::ComputerTurn:
                processComputerTurns();
                break;

            case TurnPhase::RoundEnd:
                finishRound();
                break;

            case TurnPhase::Finished:
                throw std::logic_error("Finished phase with running game");
        }
    }

    field.clearRemovedRobots();
    renderFrame();
    renderer.drawResult(result);
    return result;
}

bool Game::executeCommand(Robot& robot, const Command& command) {
    switch (command.type) {
        case Action::Wait:
            return true;

        case Action::Move:
            handleMove(robot, command.direction);
            break;

        case Action::UseAbility:
            handleAbility(robot, command);
            break;

        case Action::UseItem:
            handleItem(robot, command.item);
            break;

        default:
            break;
    }

    return false;
}

void Game::handleAbility(Robot& robot, const Command& command) {
    const bool isPlayer = robot.getFaction() == Faction::Player;
    const IAbility* ability = robot.getAbility(command.ability);

    if (!ability) {
        if (isPlayer) {
            setMessage("Способность не изучена");
        }
        return;
    }

    if (!ability->canUse(robot)) {
        if (isPlayer) {
            setMessage("Недостаточно энергии");
        }
        return;
    }

    if (!robot.canUseAbility()) {
        if (robot.spendEnergy(ability->getEnergyCost())) {
            robot.onAbilityAttempt();
            
            if (isPlayer) setMessage("Перегрузка! Способность не сработала!");
        }
        return;
    }

    const Point previousPosition = robot.getPosition();
    const bool success = robot.useAbility(command.ability, field, command.target);

    if (!success) {
        if (isPlayer) setMessage("Не удалось применить способность");
        return;
    }

    if (isPlayer) clearMessage();

    if (robot.getPosition() != previousPosition) {
        applyCellStatuses(robot, robot.getPosition());
    }
}

void Game::handleItem(Robot& robot, ItemType type) {
    if (robot.getFaction() != Faction::Player) return;

    auto item = robot.takeItem(type);

    if (!item) {
        setMessage("Нет такого предмета в инвентаре");
        return;
    }

    const std::string name = item->getName();
    item->apply(robot);
    setMessage("Использован: " + name);
}

void Game::refreshView() {
    updatePlayerVision();
    renderFrame();
}

void Game::renderFrame() {
    std::optional<Point> cursorPosition;

    const Robot* player = field.getPlayer();

    if (player && player->isAlive() && playerController.isTargetting()) {
        cursorPosition = playerController.getCursorPosition();
    }

    renderer.render(cursorPosition);
}

void Game::startRound() {
    checkGameEnd();

    if (result != LevelResult::Running) return;

    Robot* player = field.getPlayer();

    if (player->hasAbilityChoise()) {
        phase = TurnPhase::AbilitySelection;
    } else {
        phase = TurnPhase::PlayerTurnStart;
    }
}

void Game::startPlayerTurn() {
    processComputerAbilityChoises();

    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    player->tickStatusesStart();

    if (!player->isAlive()) {
        phase = TurnPhase::PlayerTurnEnd;
        return;
    }

    setMessage("Твой ход!");
    updatePlayerVision();

    if (player->getCurrentSpeed() <= 0) phase = TurnPhase::PlayerTurnEnd;
    else phase = TurnPhase::PlayerAction;
}

void Game::finishPlayerTurn() {
    Robot* player = field.getPlayer();

    if (!player) {
        checkGameEnd();
        return;
    }

    player->tickStatusesEnd();
    player->removeExpiredStatuses();

    if (!player->isAlive()) {
        field.removeRobot(player);
        checkGameEnd();
        return;
    }

    clearMessage();
    phase = TurnPhase::ComputerTurn;
}

void Game::computerTurn(Robot& robot) {
    robot.tickStatusesStart();

    int attmepts = 0;
    bool turnFinished = false;

    while (robot.isAlive() && robot.getCurrentSpeed() > 0 && !turnFinished && result == LevelResult::Running) {
        if (attmepts >= MAX_ATTEMTPS) break;

        const Command command = robot.makeTurn(field);
        attmepts++;

        turnFinished = executeCommand(robot, command);
        if (turnFinished || playerIsDead()) break;

        refreshView();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    robot.tickStatusesEnd();
    robot.removeExpiredStatuses();

    if (!robot.isAlive()) field.removeRobot(&robot);
}

void Game::processComputerTurns() {
    for (Robot* robot : field.getAllRobots()) {
        if (result != LevelResult::Running) break;
        if (robot->getFaction() == Faction::Player) continue;
        if (!robot->isAlive()) continue;

        computerTurn(*robot);

        if (playerIsDead()) {
            checkGameEnd();
            break;
        }
    }

    field.clearRemovedRobots();
    if (result == LevelResult::Running) phase = TurnPhase::RoundEnd;
}

void Game::finishRound() {
    checkGameEnd();

    if (result != LevelResult::Running) return;

    spawnRobotsFromFactories();
    restoreEnergyAndSpeed();
    updatePlayerVision();
    phase = TurnPhase::RoundStart;
}

void Game::processPlayerCommand(const Command& command) {
    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    bool turnFinished = executeCommand(*player, command);

    if (turnFinished || !player->isAlive() || player->getCurrentSpeed() <= 0) {
        phase = TurnPhase::PlayerTurnEnd;
        return;
    }

    updatePlayerVision();
}

bool Game::handleMove(Robot& robot, Direction direction) {
    if (!robot.canMove()) {
        if (robot.getFaction() == Faction::Player) {
            setMessage("Замедлнение: движение заблокировано");
        }
        return false;
    }

    Point currentPos = robot.getPosition();

    Point targetPos;
    switch (direction) {
        case Direction::Up: 
            targetPos = Point{currentPos.x, currentPos.y - 1};
            break;
        case Direction::Down:
            targetPos = Point{currentPos.x, currentPos.y + 1};
            break;
        case Direction::Right: 
            targetPos = Point{currentPos.x + 1, currentPos.y};
            break;
        case Direction::Left:
            targetPos = Point{currentPos.x - 1, currentPos.y};
            break;
        case Direction::Stop:
            return false;
        default:
            return false;
    }

    Robot* other = field.getRobotAtPoint(targetPos);
    if (other != nullptr && other->isAlive()) {
        if (robot.spendEnergy(INTERACT_ENERGY_COST)) {
            robot.interactWith(*other);
            if (!other->isAlive()) {
                field.removeRobot(other);
            }
        } else {
            if (robot.getFaction() == Faction::Player) {
                setMessage("Не хватает энергии для взаимодействия");
            }
        }
        return false;
    }

    Factory* factory = field.getFactoryAt(targetPos);

    if (factory != nullptr) {
        if (robot.getFaction() == Faction::Enemy) {
            return false;
        }

        if (!robot.spendEnergy(INTERACT_ENERGY_COST)) {
            if (robot.getFaction() == Faction::Player) {
                setMessage("Не хватает энергии для атаки завода");
            }
            return false;
        }

        factory->takeDamage(robot.getAttackPower());

        if (!factory->isAlive()) {
            field.removeFactory(factory);

            if (robot.getFaction() == Faction::Player) {
                setMessage("Завод уничтожен!");
            }
        } else if (robot.getFaction() == Faction::Player) {
            setMessage("Здоровье завода: " + std::to_string(factory->getCurrentHP()) + "/" + std::to_string(factory->getMaxHP()));
        }

        return false;
    }

    if (!field.isPassable(targetPos)) {
        return false;
    }

    const int cellCost = field.getCell(targetPos).getMovementCost();

    if (robot.getCurrentSpeed() < cellCost) {
        if (robot.getFaction() == Faction::Player) {
            setMessage("Недостаточно скорости: нужно: " +
                    std::to_string(cellCost) + ", осталось: " +
                    std::to_string(robot.getCurrentSpeed()));
        }
        return false;
    }

    if (!field.moveRobot(&robot, targetPos)) {
        return false;
    }

    robot.spendSpeed(cellCost);

    if (robot.getFaction() == Faction::Player) {
        clearMessage();
    }

    applyCellStatuses(robot, targetPos);
    return true;
}

void Game::restoreEnergyAndSpeed() {
    for (Robot* robot : field.getAllRobots()) {
        robot->restoreEnergy(RESTORING_ENERGY);
        robot->restoreSpeed();
    }
}

void Game::spawnRobotsFromFactories() {
    for (Factory* factory : field.getAllFactories()) {
        factory->spawnRobot(field);
    }
}

void Game::updatePlayerVision() {
    const Robot* player = field.getPlayer();
    if (player == nullptr || !player->isAlive()) {
        return;
    }
    
    Point playerPos = player->getPosition();
    if (playerPos.x != -1 && playerPos.y != -1) {
        field.updateVisibility(playerPos, VISION_RADIUS);
    }
}

void Game::setMessage(const std::string& message) {
    lastMessage = message;
}

const std::string& Game::getMessage() const {
    return lastMessage;
}

void Game::clearMessage() {
    lastMessage = "";
}

bool Game::playerIsDead() const {
    const Robot* player = field.getPlayer();
    return player == nullptr || !player->isAlive();
}

bool Game::allEnemiesAreDead() const {
    for (const Robot* robot : field.getAllRobots()) {
        if (robot->getFaction() == Faction::Enemy && robot->isAlive()) {
            return false;
        }
    }
    return true;
}

void Game::checkGameEnd() {
    if (result != LevelResult::Running) return;

    if (playerIsDead()) result = LevelResult::Defeat;
    else if (allEnemiesAreDead() && field.getAllFactories().empty()) result = LevelResult::Victory;
    if (result != LevelResult::Running) phase = TurnPhase::Finished;
}   

void Game::processComputerAbilityChoises() {
    for (Robot* robot : field.getAllRobots()) {
        if (!robot->isAlive()) continue;
        if (robot->getFaction() == Faction::Player) continue;
        if (!robot->hasAbilityChoise()) continue;

        std::vector<Abilities> available;

        for (Abilities ability : {Abilities::Heal, Abilities::Teleportation}) {
            const auto* learned = robot->getAbility(ability);

            if (!learned || learned->getCurrentLevel() < 3) {
                available.push_back(ability);
            }
        }

        if (available.empty()) continue;

        int index = RandomGenerator::getInstance().getInt(0, static_cast<int>(available.size()) - 1);

        robot->learnOrUpgradeAbility(available[index]);
    }
}

void Game::processPlayerAbilityChoise(const Command& command) {
    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    if (command.type != Action::UseAbility || command.ability == Abilities::None) return;

    if (player->learnOrUpgradeAbility(command.ability)) {
        setMessage("Изучено: " + std::string(to_string(command.ability)));
    } else {
        setMessage("Эта способность имеет максимальный уровень, выберите другую!");
    }

    if (!player->hasAbilityChoise()) {
        phase = TurnPhase::PlayerTurnStart;
    }
}

void Game::applyCellStatuses(Robot& robot, const Point& position) {
    const Cell& cell = field.getCell(position);
    if (!cell.hasStatuses()) return;

    const auto& types = cell.getStatusTypes();
    int index = RandomGenerator::getInstance().getInt(0, static_cast<int>(types.size()) - 1);
    StatusType chosen = types[index];

    if (chosen == StatusType::ItemDrop && robot.getFaction() != Faction::Player) {
        return;
    }

    std::unique_ptr<IStatus> status;

    if (chosen == StatusType::ItemDrop) {
        auto item = itemCreator.createItem(itemCreator.randomItemType());
        status = std::make_unique<ItemDrop>(std::move(item));
    } else {
        status = statusCreator.createStatus(chosen);
    }

    if (!status) return;

    std::string name = status->getName();
    robot.addStatus(std::move(status));
    field.removeCellStatusAt(position, index);

    if (robot.getFaction() == Faction::Player) {
        setMessage("Вы получили статус: " + name);
    }
}