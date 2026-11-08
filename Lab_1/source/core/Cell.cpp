#include "core/Cell.hpp"
#include "core/RandomGenerator.hpp"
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

void Cell::setRobot(Robot* robot) {
    this->robot = robot;
}

void Cell::setFactory(Factory* factory) {
    this->factory = factory;
}

void Cell::clearRobot() {
    this->robot = nullptr;
}

//возможно позже будет добавлена логика уничтожения заводов

Robot* Cell::getRobot() const {
    return robot;
}

Factory* Cell::getFactory() const {
    return factory;
}

bool Cell::hasRobot() const {
    return robot != nullptr; // проверку на жизнь
}

bool Cell::hasFactory() const {
    return factory != nullptr;
}

bool Cell::isOccupied() const {
    
    //if (robot != nullptr && factory != nullptr) {}
    //Можно обработать этот ошибочный случай

   return robot != nullptr || factory != nullptr;
}

bool Cell::hasStatuses() const {
    return !statusTypes.empty();
}

int Cell::getStatusCount() const {
    return static_cast<int>(statusTypes.size());
}

const std::vector<StatusType>& Cell::getStatusTypes() const {
    return statusTypes;
}

void Cell::addStatusType(StatusType type) {
    statusTypes.push_back(type);
}

void Cell::removeStatusTypeAt(int index) {
    if (index >= 0 && index < static_cast<int>(statusTypes.size())) {
        statusTypes.erase(statusTypes.begin() + index);
    }
}