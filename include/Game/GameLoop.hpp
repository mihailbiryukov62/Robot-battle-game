#pragma once

#include "Field/Field.hpp"
#include "Robots/Robot.hpp"
#include "Field/Factory.hpp"
#include "Items/ItemCreator.hpp"
#include "Statuses/StatusCreator.hpp"
#include "Game/LevelResult.hpp"
#include "Field/Spawner.hpp"
#include "Game/TurnPhase.hpp"
#include "Game/GameLoopState.hpp"
#include "Game/DifficultyConfig.hpp"

#include <string>
#include <vector>

class GameLoop {
private:
    Field field;
    std::string lastMessage;

    ItemCreator itemCreator;
    StatusCreator statusCreator;

    LevelResult result = LevelResult::Running;
    TurnPhase phase = TurnPhase::RoundStart;

    std::vector<Robot*> computerRobots;
    size_t computerIndex = 0;
    int computerAttemts = 0;

    bool lastComputerStepVisible = false;
    DifficultyConfig difficultyConfig;
    bool playerAbilityUsed = false;

    void setMessage(const std::string& message);
    void clearMessage();

    void updatePlayerVision();
    void spawnRobotsFromFactories();
    void restoreEnergyAndSpeed();

    void startRound();
    void startPlayerTurn();
    void finishPlayerTurn();
    void processComputerTurns();
    void finishComputerTurns();
    void finishRound();

    void processPlayerCommand(const Command& command);
    void processPlayerAbilityChoise(const Command& command);
    void processComputerAbilityChoises();

    bool executeCommand(Robot& robot, const Command& command);

    void handleAbility(Robot& robot, const Command& command);
    void handleItem(Robot& robot, ItemType type);
    bool handleMove(Robot& robot, Direction direction);

    void checkGameEnd();
    bool playerIsDead() const;
    bool allEnemiesAreDead() const;

    void applyCellStatuses(Robot& robot, const Point& position);
    void applyRandomPlayerStatus(Robot& player);

    bool hasAvailableAbilityChoise(const Robot& player) const;
    void updateAbilityChoisePhase(Robot& player);

public:
    explicit GameLoop(Field&& generatedField, const DifficultyConfig& difficultyConfig = DifficultyConfig{});
    explicit GameLoop(const GameLoopState& state, const DifficultyConfig& difficultyConfig = DifficultyConfig{});

    void advance();
    void submitCommand(const Command& command);
    void requestExit();

    TurnPhase getPhase() const;
    LevelResult getResult() const;
    const Field& getField() const;
    const std::string& getMessage() const;
    const DifficultyConfig& getDifficultyConfig() const;
    bool isPlayerAbilityUsed() const;
    bool wasComputerStepVisible() const;

    void startNextLevel(Field&& generatedField);
    bool canSave() const;
    GameLoopState getState() const;
};