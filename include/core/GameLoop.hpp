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

    void setMessage(const std::string& message);
    const std::string& getMessage() const;
    void clearMessage();

    void updatePlayerVision();

    void spawnRobotsFromFactories();

    void robotTurn(Robot& robot);
    void handleAbility(Robot& robot, const Command& command);
    void handleItem(Robot& robot, ItemType type);
    void refreshView();
    void renderFrame();

    bool handleMove(Robot& robot, Direction direction);

    void checkGameEnd();
    bool playerIsDead() const;
    bool allEnemiesAreDead() const;

    void restoreEnergyAndSpeed();

    void processAbilityChoises();
    void processPlayerAbilityChoises(Robot* player);
    void applyCellStatuses(Robot& robot, const Point& position);

public:
    Game(size_t width = 20, size_t height = 20, const LevelConfig& config = LevelConfig{});
    LevelResult run();
};