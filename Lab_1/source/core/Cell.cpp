#include "core/Cell.hpp"
#include <stdexcept>

Cell::Cell(bool passable, int movementCost) {
    this->is_passable = passable;
    this->movementCost = movementCost;
}

bool Cell::isPassable() const {
    return is_passable;
}

void Cell::setPassable(bool passable) {
    is_passable = passable;
}

int Cell::getMovementCost() const {
    return movementCost;
}

void Cell::setMovementCost(int movementCost) {
    if (movementCost < 1) {
        throw std::invalid_argument("Movement cost must be positive");
    }
    this->movementCost = movementCost;
}