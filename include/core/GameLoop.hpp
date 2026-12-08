#pragma once

#include "Field.hpp"
#include "Robot.hpp"
#include "Factory.hpp"
#include "Controllers/PlayerController.hpp"
#include "Controllers/RandomController.hpp"
#include "CLIRenderer.hpp"
#include "InputHandler.hpp"
#include "RandomGenerator.hpp"
#include "Items/ItemCreator.hpp"
#include "Statuses/StatusCreator.hpp"
#include "LevelResult.hpp"
#include "Spawner.hpp"
#include "KeyBindings.hpp"
#include "TurnPhase.hpp"

#include <string>

class Game {
private:
    KeyBindings keyBindings;
    InputHandler inputHandler;

    PlayerController playerController;

    Field field;
    std::string lastMessage;

    CLIRenderer renderer;

    ItemCreator itemCreator;
    StatusCreator statusCreator;

    LevelResult result = LevelResult::Running;
    TurnPhase phase = TurnPhase::RoundStart;

    void setMessage(const std::string& message);
    const std::string& getMessage() const;
    void clearMessage();

    void updatePlayerVision();
    void spawnRobotsFromFactories();
    void restoreEnergyAndSpeed();

    void refreshView();
    void renderFrame();

    void startRound();
    void startPlayerTurn();
    void finishPlayerTurn();
    void processComputerTurns();
    void finishRound();

    void processPlayerCommand(const Command& command);
    void processPlayerAbilityChoise(const Command& command);
    void processComputerAbilityChoises();

    void computerTurn(Robot& robot);

    bool executeCommand(Robot& robot, const Command& command);

    void handleAbility(Robot& robot, const Command& command);
    void handleItem(Robot& robot, ItemType type);
    bool handleMove(Robot& robot, Direction direction);

    void checkGameEnd();
    bool playerIsDead() const;
    bool allEnemiesAreDead() const;

    void applyCellStatuses(Robot& robot, const Point& position);

public:
    Game(size_t width = 20, size_t height = 20, const LevelConfig& config = LevelConfig{});
    LevelResult run();
};