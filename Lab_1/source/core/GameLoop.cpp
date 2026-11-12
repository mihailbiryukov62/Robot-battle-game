#include "core/GameLoop.hpp"
#include "core/RandomGenerator.hpp"
#include "Statuses/StatusCreator.hpp"
#include "Items/ItemCreator.hpp"
#include "Statuses/ItemDrop.hpp"
#include <iostream>
#include <thread>
#include <random>

namespace {
    constexpr int RESTORING_ENERGY = 2;
    constexpr int MIN_DISTANCE_BETWEEN_ROBOTS = 5;
    constexpr int VISION_RADIUS = 5;
    constexpr int INTERACT_ENERGY_COST = 3;
}

Game::Game() :
    field(20, 20),
    renderer(field, lastMessage),
    gameRunning(true)
{
    placeEntities();    
}

void Game::run() {
    updatePlayerVision();
    renderer.render();

    while (gameRunning) {
        addingAbilities();

        for (Robot* robot : field.getAllRobots()) {
            if (!robot->isAlive()) continue;
            robotTurn(*robot);
            if (!gameRunning) break;
        }

        spawnRobotsFromFactory();
        restroreEnergyAndSpeed();
        updatePlayerVision();
        renderer.render();
        checkGameEnd();
    }
}

void Game::robotTurn(Robot& robot) {
    bool isPlayer = robot.getFaction() == Faction::Player;

    robot.tickStatusesStart();

    if (!robot.isAlive()) {
        robot.tickStatusesEnd();
        robot.removeExpiredStatuses();
        return;
    }

    if (isPlayer) setMessage("Твой ход!");
    updatePlayerVision();
    renderer.render();

    int attempt = 0;
    while (robot.getCurrentSpeed() > 0) {
        if (attempt > 15) break;

        Command command = robot.makeTurn(field, inputHandler);

        if (command.type == Action::Exit) {
            gameRunning = false;
            break;
        }

        if (command.type == Action::CycleRenderMode) {
            renderer.cycleRenderMode();
            renderer.render();
            continue;
        }

        if (command.type == Action::Move) {
            bool success = handleMove(robot, command.direction);
            if (success) clearMessage();
        } else if (command.type == Action::Wait) {
            break;
        } else if (command.type == Action::CursorMove) {
            renderer.render();
            continue;
        } else if (command.type == Action::UseAbility){
            IAbility* abil = robot.getAbility(command.ability);

            if (!robot.canUseAbility()) {
                if (!abil) {
                    if (isPlayer) setMessage("Способность не изучена");
                    continue;
                }
                robot.spendEnergy(abil->getEnergyCost());
                robot.onAbilityAttempt();
                if (isPlayer) setMessage("Перегрузка! Способность не сработала!");
                
                updatePlayerVision();
                renderer.render();
                continue;

            }
            if (abil && !abil->canUse(robot)) {
                if (isPlayer) setMessage("Недостаточно энергии для применения способности");
                continue;
            } else {
                if (command.ability == Abilities::AOE_Hit) {
                    robot.useAbility(Abilities::AOE_Hit, field);
                }
                if (command.ability == Abilities::LongHit) {
                    robot.useAbility(Abilities::LongHit, field, command.target);
                }
                if (command.ability == Abilities::Heal) {
                    robot.useAbility(Abilities::Heal);
                }
                if (command.ability == Abilities::Teleportation) {
                    robot.useAbility(Abilities::Teleportation, field, command.target);
                    applyCellStatuses(robot, robot.getPosition());
                }
            }
        } else if (command.type == Action::UseItem) {
            if (robot.getFaction() == Faction::Player) {
            auto item = robot.takeItem(command.item);
            if (item) {
                std::string name = item->getName();
                item->apply(robot);
                setMessage("Использован: " + name);
            } else {
                setMessage("Нет такого предмета в инвентаре");
            }
        }
        updatePlayerVision();
        renderer.render();
        continue;
        } else {
            break;
        }

        attempt++;
        updatePlayerVision();
        renderer.render();

        if (robot.getFaction() != Faction::Player) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    robot.tickStatusesEnd();
    robot.removeExpiredStatuses();
    if (isPlayer) clearMessage();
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
            break;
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

    if (!field.isPassable(targetPos)) {
        return false;
    }

    int cellCost = field.getCell(targetPos).getMovementCost();
    if (!robot.spendSpeed(cellCost)) {
        if (robot.getFaction() == Faction::Player) {
            setMessage("Недостаточно скорости: нужно: " + 
                       std::to_string(cellCost) + ", осталось: " + 
                       std::to_string(robot.getCurrentSpeed()));
        }
        return false;
    }
    field.moveRobot(&robot, targetPos);
    applyCellStatuses(robot, targetPos);
    return true;
}

void Game::restroreEnergyAndSpeed() {
    for (Robot* robot : field.getAllRobots()) {
        robot->restoreEnergy(RESTORING_ENERGY);
        robot->restoreSpeed();
    }
}

void Game::placeEntities() {
    Point factoryPos = field.findFactoryPlacement();
    if (factoryPos != Point{-1, -1}) {
        auto factory = std::make_unique<Factory>(factoryPos, 15);
        field.addFactory(std::move(factory));
    }

    Point playerStartPosition = field.findRobotPlacement();
    auto player = std::make_unique<Robot>(Faction::Player, playerStartPosition, Rank::Scrapper);
    player->setController(std::make_unique<PlayerController>());
    field.addRobot(std::move(player));

    Point firstEnemyStartPosition = field.findRobotPlacement();
    auto fEnemy = std::make_unique<Robot>(Faction::Enemy, firstEnemyStartPosition, Rank::Scrapper);
    fEnemy->setController(std::make_unique<RandomController>());
    field.addRobot(std::move(fEnemy));

    Point secondEnemyStartPosition = field.findRobotPlacement();
    auto sEnemy = std::make_unique<Robot>(Faction::Enemy, secondEnemyStartPosition, Rank::Scrapper);
    sEnemy->setController(std::make_unique<RandomController>());
    field.addRobot(std::move(sEnemy));

    Point teammateStartPosition = field.findRobotPlacement();
    auto teammate = std::make_unique<Robot>(Faction::Teammate, teammateStartPosition, Rank::Scrapper);
    teammate->setController(std::make_unique<RandomController>());
    field.addRobot(std::move(teammate));
}

void Game::spawnRobotsFromFactory() {
    Factory* factory = field.getFactory();
    if (factory == nullptr) return;
    factory->spawnRobot(field);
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
    auto robots = field.getAllRobots();
    Robot* player = nullptr;
    for (const auto& robot : robots) {
        if (robot->getFaction() == Faction::Player) {
            player = robot;
            break;
        }
    }
    return player && !player->isAlive();
}

bool Game::allEnemiesIsDead() const {
    auto robots = field.getAllRobots();
    bool flag = true;
    for (const auto& robot : robots) {
        if (robot->getFaction() == Faction::Enemy && robot->isAlive()) {
            flag = false;
        }
    }
    return flag;
}

void Game::checkGameEnd() {
    if (playerIsDead()) {
        std::cout << "Поражение" << std::endl;
        gameRunning = false;
    } else if (allEnemiesIsDead()) {
        std::cout << "Победа" << std::endl;
        gameRunning = false;
    }
}

void Game::addingAbilities() {
    for (Robot* robot : field.getAllRobots()) {
        if (!robot->hasAbilityChoise()) continue;
        if (robot->getFaction() == Faction::Player) {
            processAbilityChoises(robot);
            continue;
        }

        Abilities ability = static_cast<Abilities>(RandomGenerator::getInstance().getInt(
            static_cast<int>(Abilities::Heal), static_cast<int>(Abilities::Teleportation)));
        while (robot->hasAbilityChoise()) {
            robot->learnOrUpgradeAbility(ability);
        }
    }
}

void Game::processAbilityChoises(Robot* player) {
    while (player->hasAbilityChoise() && gameRunning) {
        renderer.drawAbilityMenu(player);
        clearMessage();

        inputHandler.clearInputBuffer();
        Command cmd = inputHandler.getNextCommand();

        if (cmd.type == Action::Exit) {
            gameRunning = false;
            return;
        }
        
        if (cmd.type != Action::UseAbility || cmd.ability == Abilities::None) continue;

        if (player->learnOrUpgradeAbility(cmd.ability)) {
            setMessage("Изучено: " + std::string(to_string(cmd.ability)));
        } else {
            setMessage("Эта способность имеет максимальный уровень, выберите другую!");
        }
    }
    renderer.render();
}

void Game::applyCellStatuses(Robot& robot, const Point& position) {
    Cell& cell = field.getCell(position);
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
    cell.removeStatusTypeAt(index);

    if (robot.getFaction() == Faction::Player) {
        setMessage("Вы получили статус: " + name);
    }
}