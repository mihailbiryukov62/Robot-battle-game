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
#include <vector>
#include <string>

class Game {
private:
    Field field;
    CLIRenderer renderer;
    InputHandler inputHandler;
    ItemCreator itemCreator;
    StatusCreator statusCreator;
    std::string lastMessage;
    bool gameRunning;

    void setMessage(const std::string& message);
    const std::string& getMessage() const;
    void clearMessage();

    void updatePlayerVision();

    void placeEntities();

    void spawnRobotsFromFactory();

    void robotTurn(Robot& robot);
    bool handleMove(Robot& robot, Direction direction);

    void checkGameEnd();
    bool playerIsDead() const;
    bool allEnemiesIsDead() const;

    void restroreEnergyAndSpeed();

    void addingAbilities();
    void processAbilityChoises(Robot* player);
    //Command readMenuInput(const Robot* player);
    void applyCellStatuses(Robot& robot, const Point& position);

public:
    Game();
    void run();
};