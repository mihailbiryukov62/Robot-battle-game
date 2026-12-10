#include "core/GameLoop.hpp"
#include "core/RandomGenerator.hpp"
#include "Statuses/StatusCreator.hpp"
#include "Items/ItemCreator.hpp"
#include "Statuses/ItemDrop.hpp"

#include <stdexcept>

namespace {
    constexpr int RESTORING_ENERGY = 2;
    constexpr int VISION_RADIUS = 5;
    constexpr int INTERACT_ENERGY_COST = 3;
    constexpr int MAX_ATTEMTPS = 15;
}

GameLoop::GameLoop(Field&& generatedField, const DifficultyConfig& difficultyConfig) :
    field(std::move(generatedField)), difficultyConfig(difficultyConfig) {
    if (!field.getPlayer() || !field.getPlayer()->isAlive()) {
        throw std::invalid_argument("Level must contain a living player");
    }

    updatePlayerVision();
}

GameLoop::GameLoop(const GameLoopState& state, const DifficultyConfig& difficultyConfig) :
    field(state.field), lastMessage(state.lastMessage), difficultyConfig(difficultyConfig),
    playerAbilityUsed(state.playerAbilityUsed), phase(state.phase) {
    if (!canSave()) {
        throw std::invalid_argument("Invalid saved game phase");
    }

    const Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        throw std::invalid_argument("Saved game has no living player");
    }

    if (phase == TurnPhase::AbilitySelection && !player->hasAbilityChoise()) {
        throw std::invalid_argument("Player has no ability choices");
    }

    if (phase == TurnPhase::PlayerAction && player->getCurrentSpeed() <= 0) {
        throw std::invalid_argument("Invalid player speed");
    }

    if (!field.isVisible(player->getPosition())) {
        throw std::invalid_argument("Invalid player visibility");
    }

    if (playerAbilityUsed &&
        (!difficultyConfig.hasModifier(GameModifier::SingleAbility) ||
         phase != TurnPhase::PlayerAction)) {
        throw std::invalid_argument("Invalid ability usage state");
    }
}

void GameLoop::advance() {
    lastComputerStepVisible = false;
    if (result != LevelResult::Running) return;
    if (result != LevelResult::Running) return;

    switch (phase) {
        case TurnPhase::RoundStart:
            startRound();
            break;

        case TurnPhase::PlayerTurnStart:
            startPlayerTurn();
            break;

        case TurnPhase::PlayerTurnEnd:
            finishPlayerTurn();
            break;

        case TurnPhase::ComputerTurn:
            processComputerTurns();
            break;

        case TurnPhase::RoundEnd:
            finishRound();
            break;

        case TurnPhase::AbilitySelection:
        case TurnPhase::PlayerAction:
            return;

        case TurnPhase::Finished:
            throw std::logic_error("Finished phase with running game");
    }

    if (result != LevelResult::Running) {
        computerRobots.clear();
        field.clearRemovedRobots();
    }
}

void GameLoop::submitCommand(const Command& command) {
    if (result != LevelResult::Running) return;

    switch (phase) {
        case TurnPhase::AbilitySelection:
            processPlayerAbilityChoise(command);
            break;

        case TurnPhase::PlayerAction:
            processPlayerCommand(command);
            break;

        default:
            throw std::logic_error("Game is not waiting for player command");
    }
}

void GameLoop::requestExit() {
    if (result != LevelResult::Running) return;

    result = LevelResult::Exit;
    phase = TurnPhase::Finished;

    computerRobots.clear();
    field.clearRemovedRobots();
}

TurnPhase GameLoop::getPhase() const { return phase; }
LevelResult GameLoop::getResult() const { return result; }
const Field& GameLoop::getField() const { return field; }
bool GameLoop::wasComputerStepVisible() const { return lastComputerStepVisible; }
const DifficultyConfig& GameLoop::getDifficultyConfig() const { return difficultyConfig; }\
bool GameLoop::isPlayerAbilityUsed() const { return playerAbilityUsed; }

bool GameLoop::executeCommand(Robot& robot, const Command& command) {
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

void GameLoop::handleAbility(Robot& robot, const Command& command) {
    const bool isPlayer = robot.getFaction() == Faction::Player;
    const bool singleAbility = isPlayer && difficultyConfig.hasModifier(GameModifier::SingleAbility);

    if (singleAbility && playerAbilityUsed) {
        setMessage("В этом ходе способность уже использована");
        return;
    }

    const IAbility* ability = robot.getAbility(command.ability);

    if (!ability) {
        if (isPlayer) setMessage("Способность не изучена");
        return;
    }

    if (!ability->canUse(robot)) {
        if (isPlayer) setMessage("Недостаточно энергии");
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

    if (singleAbility) playerAbilityUsed = true;
    if (isPlayer) clearMessage();
    if (robot.getPosition() != previousPosition) applyCellStatuses(robot, robot.getPosition());
}

void GameLoop::handleItem(Robot& robot, ItemType type) {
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

void GameLoop::startRound() {
    checkGameEnd();

    if (result != LevelResult::Running) return;
    playerAbilityUsed = false;

    Robot* player = field.getPlayer();
    updateAbilityChoisePhase(*player);
}

void GameLoop::startPlayerTurn() {
    processComputerAbilityChoises();
    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    setMessage("Твой ход!");
    applyRandomPlayerStatus(*player);
    player->tickStatusesStart();

    if (!player->isAlive()) {
        phase = TurnPhase::PlayerTurnEnd;
        return;
    }

    updatePlayerVision();
    if (player->getCurrentSpeed() <= 0) phase = TurnPhase::PlayerTurnEnd;
    else phase = TurnPhase::PlayerAction;
}

void GameLoop::finishPlayerTurn() {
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
    computerRobots.clear();

    for (Robot* robot : field.getAllRobots()) {
        if (robot->getFaction() == Faction::Player) continue;
        if (!robot->isAlive()) continue;
        computerRobots.push_back(robot);
    }

    computerIndex = 0;
    computerAttemts = 0;
    phase = TurnPhase::ComputerTurn;
}

void GameLoop::processComputerTurns() {
    while (computerIndex < computerRobots.size() && !computerRobots[computerIndex]->isAlive()) {
        computerIndex++;
        computerAttemts = 0;
    }

    if (computerIndex == computerRobots.size()) {
        finishComputerTurns();
        return;
    }

    Robot& robot = *computerRobots[computerIndex];
    lastComputerStepVisible = field.isVisible(robot.getPosition());
    
    if (computerAttemts == 0) {
        robot.tickStatusesStart();
    }

    bool turnFinished = true;
    if (robot.isAlive() && robot.getCurrentSpeed() > 0) {
        const Command command = robot.makeTurn(field);
        computerAttemts++;
        turnFinished = executeCommand(robot, command);
    }

    if (!robot.isAlive() || robot.getCurrentSpeed() <= 0 || computerAttemts >= MAX_ATTEMTPS || playerIsDead()) {
        turnFinished = true;
    }

    if (turnFinished) {
        robot.tickStatusesEnd();
        robot.removeExpiredStatuses();
        
        if(!robot.isAlive()) field.removeRobot(&robot);

        computerIndex++;
        computerAttemts = 0;
    }

    updatePlayerVision();
    lastComputerStepVisible = lastComputerStepVisible || field.isVisible(robot.getPosition());

    if (playerIsDead()) {
        checkGameEnd();
        finishComputerTurns();
        return;
    }

    if (computerIndex == computerRobots.size()) {
        finishComputerTurns();
    }
}

void GameLoop::finishComputerTurns() {
    computerRobots.clear();
    computerIndex = 0;
    computerAttemts = 0;
    field.clearRemovedRobots();

    if(result == LevelResult::Running) {
        phase = TurnPhase::RoundEnd;
    }
}

void GameLoop::finishRound() {
    checkGameEnd();

    if (result != LevelResult::Running) return;

    spawnRobotsFromFactories();
    restoreEnergyAndSpeed();
    updatePlayerVision();
    phase = TurnPhase::RoundStart;
}

void GameLoop::processPlayerCommand(const Command& command) {
    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    bool turnFinished = executeCommand(*player, command);
    updatePlayerVision();

    if (turnFinished || !player->isAlive() || player->getCurrentSpeed() <= 0) {
        phase = TurnPhase::PlayerTurnEnd;
        return;
    }
}

bool GameLoop::handleMove(Robot& robot, Direction direction) {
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

void GameLoop::restoreEnergyAndSpeed() {
    for (Robot* robot : field.getAllRobots()) {
        robot->restoreEnergy(RESTORING_ENERGY);
        robot->restoreSpeed();
    }
}

void GameLoop::spawnRobotsFromFactories() {
    for (Factory* factory : field.getAllFactories()) {
        factory->spawnRobot(field);
    }
}

void GameLoop::updatePlayerVision() {
    const Robot* player = field.getPlayer();
    if (player == nullptr || !player->isAlive()) {
        return;
    }
    
    Point playerPos = player->getPosition();
    if (playerPos.x != -1 && playerPos.y != -1) {
        field.updateVisibility(playerPos, VISION_RADIUS);
    }
}

void GameLoop::setMessage(const std::string& message) {
    lastMessage = message;
}

const std::string& GameLoop::getMessage() const {
    return lastMessage;
}

void GameLoop::clearMessage() {
    lastMessage = "";
}

bool GameLoop::playerIsDead() const {
    const Robot* player = field.getPlayer();
    return player == nullptr || !player->isAlive();
}

bool GameLoop::allEnemiesAreDead() const {
    for (const Robot* robot : field.getAllRobots()) {
        if (robot->getFaction() == Faction::Enemy && robot->isAlive()) {
            return false;
        }
    }
    return true;
}

void GameLoop::checkGameEnd() {
    if (result != LevelResult::Running) return;

    if (playerIsDead()) result = LevelResult::Defeat;
    else if (allEnemiesAreDead() && field.getAllFactories().empty()) result = LevelResult::Victory;
    if (result != LevelResult::Running) phase = TurnPhase::Finished;
}   

void GameLoop::processComputerAbilityChoises() {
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

void GameLoop::processPlayerAbilityChoise(const Command& command) {
    clearMessage();
    Robot* player = field.getPlayer();

    if (!player || !player->isAlive()) {
        checkGameEnd();
        return;
    }

    updateAbilityChoisePhase(*player);
    if (phase != TurnPhase::AbilitySelection) return;
    if (command.type != Action::UseAbility || command.ability < Abilities::AOE_Hit ||
        command.ability > Abilities::Teleportation) return;

    if (difficultyConfig.hasModifier(GameModifier::NoAbilityUpgrade) &&
        player->getAbility(command.ability)) {
        setMessage("Улучшение изученных способностей запрещено");
        return;
    }

    if (player->learnOrUpgradeAbility(command.ability)) {
        setMessage("Изучено: " + std::string(to_string(command.ability)));
    } else {
        setMessage("Эта способность имеет максимальный уровень, выберите другую!");
    }
    updateAbilityChoisePhase(*player);
}

void GameLoop::applyCellStatuses(Robot& robot, const Point& position) {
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

void GameLoop::startNextLevel(Field&& generatedField) {
    if (result != LevelResult::Victory || phase != TurnPhase::Finished) {
        throw std::logic_error("Current level is not completed");
    }

    field.movePlayerTo(generatedField);
    computerRobots.clear();

    computerIndex = 0;
    computerAttemts = 0;
    lastComputerStepVisible = false;
    playerAbilityUsed = false;

    field = std::move(generatedField);
    bool keepStatuses = difficultyConfig.hasModifier(GameModifier::KeepStatuses);
    field.getPlayer()->prepareForNextLevel(keepStatuses);

    result = LevelResult::Running;
    phase = TurnPhase::RoundStart;

    clearMessage();
    updatePlayerVision();
}

bool GameLoop::canSave() const {
    return result == LevelResult::Running && (phase == TurnPhase::PlayerAction || phase == TurnPhase::AbilitySelection);
}

GameLoopState GameLoop::getState() const {
    if (!canSave()) {
        throw std::logic_error("Cannot save game in current phase");
    }

    return GameLoopState{field.getState(), phase, lastMessage, playerAbilityUsed};
}

void GameLoop::applyRandomPlayerStatus(Robot& player) {
    if (!difficultyConfig.hasModifier(GameModifier::RandomStatus)) return;

    StatusType type = static_cast<StatusType>(RandomGenerator::getInstance().getInt(
        static_cast<int>(StatusType::Slowdown),
        static_cast<int>(StatusType::Shield)));

    auto status = statusCreator.createStatus(type);
    if (!status) return;

    std::string name = status->getName();
    player.addStatus(std::move(status));
    setMessage("Случайный статус: " + name);
}

bool GameLoop::hasAvailableAbilityChoise(const Robot& player) const {
    bool noUpgrade = difficultyConfig.hasModifier(GameModifier::NoAbilityUpgrade);

    for (Abilities ability : {Abilities::AOE_Hit, Abilities::LongHit, Abilities::Heal, Abilities::Teleportation}) {
        const IAbility* learned = player.getAbility(ability);
        if (!learned) return true;
        if (!noUpgrade && learned->getCurrentLevel() < 3) return true;
    }

    return false;
}

void GameLoop::updateAbilityChoisePhase(Robot& player) {
    if (!player.hasAbilityChoise()) {
        phase = TurnPhase::PlayerTurnStart;
        return;
    }

    if (!hasAvailableAbilityChoise(player)) {
        player.clearAbilityChoises();
        phase = TurnPhase::PlayerTurnStart;
        return;
    }

    phase = TurnPhase::AbilitySelection;
}