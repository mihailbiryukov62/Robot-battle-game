#pragma once
#include "Statuses/StatusType.hpp"
#include <vector>

class Robot;
class Factory;

class Cell {
private:
    bool is_passable;
    int movementCost;
    Robot* robot = nullptr;
    Factory* factory = nullptr;
    std::vector<StatusType> statusTypes;

public:
    Cell(bool passable, int movementCost = 1);
    bool isPassable() const;
    void setPassable(bool passable);

    int getMovementCost() const;
    void setMovementCost(int value);

    void setRobot(Robot* robot);
    void setFactory(Factory* factory);
    void clearRobot();
    void clearFactory();

    Robot* getRobot() const;
    Factory* getFactory() const;

    bool hasRobot() const;
    bool hasFactory() const;
    bool isOccupied() const;

    bool hasStatuses() const;
    int getStatusCount() const;
    const std::vector<StatusType>& getStatusTypes() const;
    void addStatusType(StatusType type);
    void removeStatusTypeAt(int index);
};