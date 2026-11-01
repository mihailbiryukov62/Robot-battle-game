#pragma once

class Cell {
private:
    bool is_passable;
    int movementCost;

public:
    Cell(bool passable, int movementCost = 1);
    bool isPassable() const;
    void setPassable(bool passable);

    int getMovementCost() const;
    void setMovementCost(int value);
};