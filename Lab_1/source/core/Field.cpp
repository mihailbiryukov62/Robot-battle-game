#include "core/Field.hpp"
#include <stdexcept>
#include <random>
#include <queue>
#include <cmath>

constexpr int MIN_FIELD_SIZE = 20;
constexpr int MAX_FIELD_SIZE = 50;

constexpr int ID_EMPTY_CELL = -1;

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
    robotID_grid.assign(this->height, std::vector<int>(this->width, ID_EMPTY_CELL));
    factoryGrid.assign(this->height, std::vector<Factory*>(this->width, nullptr));
    
    generateObstacles();
    ensureConnectivity();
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

const Cell Field::getCell(const Point& point) const{
    validatePoint(point);
    return grid[point.y][point.x];
}

bool Field::isPassable(const Point& point) const {
    if (!insideField(point)) return false;
    if (!grid[point.y][point.x].isPassable()) return false;

    int ID = robotID_grid[point.y][point.x];
    if (ID != ID_EMPTY_CELL) {
        auto iter = robots.find(ID);
        if (iter != robots.end() && iter->second->isAlive()) {
            return false;
        }
    }

    if (factoryGrid[point.y][point.x] != nullptr) {
        return false;
    }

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

Point Field::getRobotPosition(int robotID) const {
    auto iter = robotPositions.find(robotID);
    if (iter != robotPositions.end()) {
        return iter->second;
    }
    return Point{-1, -1};
}

Robot* Field::getRobotByID(int ID) const {
    auto iter = robots.find(ID);
    if (iter != robots.end()) {
        return iter->second.get();
    } else {
        return nullptr;
    }
}

Robot* Field::getRobotAtPoint(const Point& point) const {
    if (!insideField(point)) return nullptr;
    
    int ID = robotID_grid[point.y][point.x];
    if (ID == ID_EMPTY_CELL) return nullptr;

    auto iter = robots.find(ID);
    if (iter != robots.end() && iter->second->isAlive()) {
        return iter->second.get();
    }
    return nullptr;
}

const std::vector<Robot*> Field::getAllRobots() const {
    std::vector<Robot*> result;
    for (const auto& iter : robots) {
        result.push_back(iter.second.get());
    }
    return result;
}

bool Field::addRobot(std::unique_ptr<Robot> newRobot, const Point& position) {
    validatePoint(position);
    if (!isPassable(position)) return false;

    int ID = newRobot->getID();
    robots[ID] = std::move(newRobot);
    robotPositions[ID] = position;
    robotID_grid[position.y][position.x] = ID;
    return true;
}

bool Field::moveRobot(int robotID, const Point& to) {
    auto robotIter = robots.find(robotID);
    if (robotIter == robots.end() || !robotIter->second->isAlive()) {
        return false;
    }

    auto positionIter = robotPositions.find(robotID);
    if (positionIter == robotPositions.end()) {
        return false; //возможно стоит заменить на исключение
    }
    const Point from = positionIter->second;
    if (!insideField(to) || !isPassable(to)) {
        return false;
    }

    robotID_grid[from.y][from.x] = ID_EMPTY_CELL;
    robotID_grid[to.y][to.x] = robotID;
    robotPositions[robotID] = to;
    return true;
}

const Robot* Field::getPlayer() const {
    for (const auto& robot : robots) {
        if (robot.second->getFaction() == Faction::Player) {
            return robot.second.get();
        }
    }
    throw std::runtime_error("Player robot not found on the field");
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
            const Point robotPos = getRobotPosition(robot->getID());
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
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, potencialPoints.size() - 1);
    return potencialPoints[dist(gen)];
}

bool Field::addFactory(std::unique_ptr<Factory> factory) {
    for (const Point& point : factory->getOccupiedPoints()) {
        if (!isPassable(point)) return false;
    }

    Factory* tmpFactory = factory.get();
    for (const Point& point : factory->getOccupiedPoints()) {
        factoryGrid[point.y][point.x] = tmpFactory;
    }
    this->factory = std::move(factory);
    return true;
}

Factory* Field::getFactory() const {
    return factory.get();
}

Factory* Field::getFactoryAt(const Point& point) const {
    validatePoint(point);
    return factoryGrid[point.y][point.x];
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

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, passablePoints.size() - 1);
    return passablePoints[dist(gen)];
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