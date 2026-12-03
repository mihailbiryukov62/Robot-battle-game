#include "core/Field.hpp"
#include <stdexcept>
#include <random>
#include <queue>
#include <algorithm>

namespace {
    constexpr int MIN_FIELD_SIZE = 20;
    constexpr int MAX_FIELD_SIZE = 50;
}

Field::Field(size_t width, size_t height) {
    if (width < MIN_FIELD_SIZE || width > MAX_FIELD_SIZE || height < MIN_FIELD_SIZE ||
        height > MAX_FIELD_SIZE) {
        throw std::invalid_argument("Field size must be if range [" +
            std::to_string(MIN_FIELD_SIZE) + ", " + 
            std::to_string(MAX_FIELD_SIZE) + "]");
    }
    this->width = width;
    this->height = height;

    grid.assign(this->height, std::vector<Cell>(this->width, Cell(true)));
    visible.assign(this->height, std::vector<bool>(this->width, false));
    explored.assign(this->height, std::vector<bool>(this->width, false));
    
    generateObstacles();
    ensureConnectivity();
    generateStatuses();
}

size_t Field::getWidth() const { return width; }
size_t Field::getHeight() const { return height; }

bool Field::insideField(const Point& position) const {
    return position.x >= 0 && position.x < static_cast<int>(width) && 
           position.y >= 0 && position.y < static_cast<int>(height);
}

void Field::validatePoint(const Point& position) const {
    if (!insideField(position)) {
        throw std::out_of_range("Point outside of Field");
    }
}

Cell& Field::getCell(const Point& point) {
    validatePoint(point);
    return grid[point.y][point.x];
}

bool Field::isPassable(const Point& point) const {
    if (!insideField(point)) return false;
    if (!grid[point.y][point.x].isPassable()) return false;
    if (grid[point.y][point.x].getRobot() != nullptr) return false;
    if (grid[point.y][point.x].getFactory() != nullptr) return false;
    return true;
}

std::vector<Point> Field::findPassableCells() {
    std::vector<Point> passableCells;
    for (size_t i = 0; i < height; ++i) {
        for (size_t j = 0; j < width; ++j) {
            Point point{j, i};
            if (isPassable(point)) {
                passableCells.push_back(point);
            }
        }
    }
    return passableCells;
}

Robot* Field::getRobotAtPoint(const Point& point) const {
    if (!insideField(point)) return nullptr;
    return grid[point.y][point.x].getRobot();
}

std::vector<Robot*> Field::getAllRobots() const {
    std::vector<Robot*> result;
    result.reserve(robots.size());

    for (const auto& robot : robots) {
        result.push_back(robot.get());
    }
    return result;
}

bool Field::addRobot(std::unique_ptr<Robot> newRobot) {
    if (!newRobot || !newRobot->isAlive()) {
        return false;
    }

    if (newRobot->getFaction() == Faction::Player && getPlayer() != nullptr) {
        return false;
    }

    const Point position = newRobot->getPosition();

    if (!isPassable(position)) {
        return false;
    }

    robots.push_back(std::move(newRobot));
    grid[position.y][position.x].setRobot(robots.back().get());

    return true; 
}

bool Field::moveRobot(Robot* robot, const Point& to) {
    if (robot == nullptr) return false;

    const auto movingRobot = std::find_if(robots.begin(), robots.end(),
        [robot](const auto& entry) { return entry.get() == robot; }
    );
    if (movingRobot == robots.end() || !robot->isAlive()) return false;

    const Point from = robot->getPosition();
    if (getRobotAtPoint(from) != robot || !isPassable(to)) return false;

    grid[from.y][from.x].clearRobot();
    robot->setPosition(to);
    grid[to.y][to.x].setRobot(robot);
    return true;
}

void Field::removeRobot(Robot* robot) {
    if (!robot) return;

    const auto owner = std::find_if(robots.begin(), robots.end(),
    [robot](const auto& entry) { return entry.get() == robot; });

    if (owner == robots.end() || robot->isAlive()) return;
    const Point position = robot->getPosition();

    removedRobots.push_back(std::move(*owner));
    robots.erase(owner);

    if (getRobotAtPoint(position) == robot) {
        grid[position.y][position.x].clearRobot();
    }
}

void Field::clearRemovedRobots() {
    removedRobots.clear();
}

Robot* Field::getPlayer() const {
    for (const auto& robot : robots) {
        if (robot->getFaction() == Faction::Player) { 
            return robot.get();
        }
    }

    return nullptr;
}

bool Field::canRobotReach(int currentSpeed, const Point& targetPosition) {
    const Cell cell = getCell(targetPosition);
    return currentSpeed >= cell.getMovementCost();
}

Point Field::findRobotPlacement() {
    std::vector<Point> allFreePoints = findPassableCells();
    const std::vector<Robot*> robots = getAllRobots();
    std::vector<Point> suitablePoints;
    for (const Point& point : allFreePoints) {
        bool tooClose = false;
        for (const Robot* robot : robots) {
            const Point robotPos = robot->getPosition();
            int distance = std::abs(robotPos.x - point.x) + std::abs(robotPos.y - point.y);
            if (distance < 5) {
                tooClose = true;
                break;
            }
        }
        if (!tooClose) {
            suitablePoints.push_back(point);
        }
    }

    if (suitablePoints.empty()) {
        suitablePoints = allFreePoints;
    }
    
    if (suitablePoints.empty()) {
        throw std::runtime_error("No suitable cells for spawn");
    }
    
    int index = RandomGenerator::getInstance().getInt(0, suitablePoints.size() - 1);
    return suitablePoints[index];
}

void Field::generateObstacles() {
    int wallsCount = (width * height) * 0.2;
    auto& generator = RandomGenerator::getInstance().getGenerator();
    std::uniform_int_distribution<int> x_distribution(0, width - 1);
    std::uniform_int_distribution<int> y_distribution(0, height - 1);

    for (int i = 0; i < wallsCount; ++i) {
        int x = x_distribution(generator);
        int y = y_distribution(generator);
        grid[y][x].setPassable(false);
    }

    int difficultCellsCount = (width * height) * 0.15;
    std::uniform_int_distribution<int> movementCost(2,3);
    for (int j = 0; j < difficultCellsCount; ++j) {
        int x = x_distribution(generator);
        int y = y_distribution(generator);
        if (grid[y][x].isPassable()) {
            grid[y][x].setMovementCost(movementCost(generator));
        }
    }
}

void Field::ensureConnectivity() {
    std::vector<Point> passableCells = findPassableCells();

    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::queue<Point> bfsQueue;

    Point start = passableCells[0];
    bfsQueue.push(start);
    visited[start.y][start.x] = true;
    int reachableCount = 0;

    while (!bfsQueue.empty()) {
        Point current = bfsQueue.front();
        bfsQueue.pop();
        reachableCount++;

        std::vector<Point> neighbors = {
            {current.x - 1, current.y},
            {current.x + 1, current.y},
            {current.x, current.y - 1},
            {current.x, current.y + 1}
        };

        for (const Point& neighbor : neighbors) {
            if (insideField(neighbor) &&
                grid[neighbor.y][neighbor.x].isPassable() &&
                !visited[neighbor.y][neighbor.x]) {
                    visited[neighbor.y][neighbor.x] = true;
                    bfsQueue.push(neighbor);
            }
        }
    }

    if (reachableCount < passableCells.size()) {
        connectIsolatedPoints(passableCells, visited);
    }
}

void Field::connectIsolatedPoints(const std::vector<Point>& passableCells,
                                   const std::vector<std::vector<bool>> visited) {
    std::vector<Point> isolated;
    for (const Point& point : passableCells) {
        if (!visited[point.y][point.x]) {
            isolated.push_back(point);
        }
    }

    for (const Point& isolatedPoint : isolated) {
        Point nearestPassable = findNearestPassable(isolatedPoint, visited);
        carvePath(isolatedPoint, nearestPassable);
    }
}

Point Field::findNearestPassable(const Point& from,
    const std::vector<std::vector<bool>>& visited) {
    Point nearest = {0, 0};
    int minDistance = MIN_FIELD_SIZE;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (visited[y][x]) {
                int distance = std::abs(from.x - x) + std::abs(from.y - y);
                if (distance < minDistance) {
                    minDistance = distance;
                    nearest = {x, y};
                }
            }
        }
    }

    return nearest;
}

void Field::carvePath(const Point& from, const Point& to) {
    int x = from.x;
    int y = from.y;
    
    while (x != to.x || y != to.y) {
        if (x < to.x) x++;
        else if (x > to.x) x--;
        
        if (y < to.y) y++;
        else if (y > to.y) y--;
        
        if (insideField({x, y})) {
            grid[y][x] = Cell(true, 1);
        }
    }
}

void Field::generateStatuses() {
    auto& rndg = RandomGenerator::getInstance();

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Cell& cell = grid[y][x];
            if (!cell.isPassable()) continue;

            if (rndg.getInt(0, 99) < 15) {
                cell.addStatusType(StatusType::ItemDrop);
                continue;
            }

            int roll = rndg.getInt(0, 99);
            int count = (roll < 3) ? 2 : (roll < 18) ? 1 : 0;

            for (int i = 0; i < count; ++i) {
                StatusType t = static_cast<StatusType>(rndg.getInt(
                    static_cast<int>(StatusType::Slowdown),
                    static_cast<int>(StatusType::Shield)));
                cell.addStatusType(t);
            }
        }
    }
}

bool Field::hasFreeSpawnCell(const Factory& factory) const {
    for (const Point& point : factory.getPotentialSpawnPoints()) {
        if (isPassable(point)) return true;
    }
    return false;
}

Point Field::findFactoryPlacement() const {
    std::vector<Point> potencialPoints;

    for (size_t y = 0; y < height - 1; ++y) {
        for (size_t x = 0; x < width - 1; ++x) {
            Point topLeftPos{x, y};

            bool allPointsFree = true;
            std::vector<Point> occupied = {{x, y}, {x + 1, y}, {x, y + 1}, {x + 1, y + 1}};
            for (const Point& point : occupied) {
                if (!isPassable(point)) {
                    allPointsFree = false;
                    break;
                }
            }
            if (!allPointsFree) continue;

            Factory tmpFactory(topLeftPos, 15); // заменить на конст
            if (!hasFreeSpawnCell(tmpFactory)) continue;
            potencialPoints.push_back(topLeftPos);
        }
    }

    if (potencialPoints.empty()) {
        return {-1, -1};
    }
    
    const int lastIndex = static_cast<int>(potencialPoints.size()) - 1;
    const int index = RandomGenerator::getInstance().getInt(0, lastIndex);
    return potencialPoints[index];
}

bool Field::addFactory(std::unique_ptr<Factory> factory) {
    if (!factory) return false;

    const auto occupiedPoints = factory->getOccupiedPoints();

    for (const Point& point : occupiedPoints) {
        if (!isPassable(point)) return false;
    }

    factories.push_back(std::move(factory));
    Factory* placedFactory = factories.back().get();

    for (const Point& point : occupiedPoints) {
        grid[point.y][point.x].setFactory(placedFactory);
    }

    return true;
}


Factory* Field::getFactory() const {
    if (factories.empty()) return nullptr;

    return factories.front().get();
}

Factory* Field::getFactoryAt(const Point& point) const {
    if (!insideField(point)) return nullptr;
    return grid[point.y][point.x].getFactory();
}

Point Field::findSpawnPointForFactory(const Factory& factory) const {
    std::vector<Point> passablePoints;
    for (const Point& point : factory.getPotentialSpawnPoints()) {
        if (isPassable(point)) {
            passablePoints.push_back(point);
        }
    }

    if (passablePoints.empty()) {
        return {-1, -1};
    }

    const int lastIndex = static_cast<int>(passablePoints.size()) - 1;
    const int index = RandomGenerator::getInstance().getInt(0, lastIndex);
    return passablePoints[index];
}

void Field::updateVisibility(const Point& playerPosition, int radius) {
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            visible[y][x] = false;
        }
    }

    for (int i = -radius; i <= radius; ++i) {
        for (int j = -radius; j <= radius; ++j) {
            if (std::abs(j) + std::abs(i) > radius) continue;
            int x = playerPosition.x + j;
            int y = playerPosition.y + i;

            if (x >= 0 && x < width && y >= 0 && y < height) {
                visible[y][x] = explored[y][x] = true;
            }
        }
    }
}

bool Field::isExplored(const Point& point) const {
    if (!insideField(point)) return false;
    return explored[point.y][point.x];
}

bool Field::isVisible(const Point& point) const {
    if (!insideField(point)) return false;
    return visible[point.y][point.x];
}