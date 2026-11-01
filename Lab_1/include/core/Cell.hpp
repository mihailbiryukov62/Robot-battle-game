#pragma once
class Robot;
class Factory;

class Cell {
private:
    bool is_passable;
    int movementCost;
    Robot* robot = nullptr;
    Factory* factory = nullptr;

public:
    Cell(bool passable, int movementCost = 1);
    bool isPassable() const;
    void setPassable(bool passable);

    int getMovementCost() const;
    void setMovementCost(int value);

    void setRobot(Robot* robot);
    void setFactory(Factory* factory);
    void clearRobot();
    //void clearFactory(); может не понадобиться, потому что заводы в моей реализации
    //не убиваемы

    Robot* getRobot() const;
    Factory* getFactory() const;

    bool hasRobot() const;
    bool hasFactory() const;
    bool isOccupied() const;
};