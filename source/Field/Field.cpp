#include "Field/Field.hpp"
#include <stdexcept>
#include <random>
#include <queue>
#include <algorithm>
#include <limits>

namespace {
    constexpr int MIN_FIELD_SIZE = 20;
    constexpr int MAX_FIELD_SIZE = 50;
}

Field::Field(size_t width, size_t height) : width(width), height(height) {
    if (width < MIN_FIELD_SIZE || width > MAX_FIELD_SIZE || height < MIN_FIELD_SIZE ||
        height > MAX_FIELD_SIZE) {
        throw std::invalid_argument("Field size must be if range [" +
            std::to_string(MIN_FIELD_SIZE) + ", " + 
            std::to_string(MAX_FIELD_SIZE) + "]");
    }

    grid.assign(height, std::vector<Cell>(width, Cell(true)));
    visible.assign(height, std::vector<bool>(width, false));
    explored.assign(height, std::vector<bool>(width, false));
}

Field::Field(const FieldState& state) : Field(state.width, state.height) {
    restoreCells(state);
    restoreFactories(state);
    restoreRobots(state);

    if (!getPlayer()) {
        throw std::invalid_argument("Field has no player");
    }

    if (!isLayoutValid()) {
        throw std::invalid_argument("Invalid field layout");
    }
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

const Cell& Field::getCell(const Point& point) const {
    validatePoint(point);
    return grid[point.y][point.x];
}

void Field::removeCellStatusAt(const Point& point, int index) {
    validatePoint(point);
    grid[point.y][point.x].removeStatusTypeAt(index);
}

bool Field::isPassable(const Point& point) const {
    if (!insideField(point)) return false;

    const Cell& cell = grid[point.y][point.x];
    return cell.isPassable() && !cell.isOccupied();
}

std::vector<Point> Field::findPassableCells() const {
    std::vector<Point> passableCells;

    for (int i = 0; i < static_cast<int>(height); ++i) {
        for (int j = 0; j < static_cast<int>(width); ++j) {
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

Point Field::findRobotPlacement() const {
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

void Field::generateRandomTerrain() {
    if (!robots.empty() || !removedRobots.empty() || !factories.empty()) {
        throw std::logic_error("Cannot generate terrain on populated field");
    }

    grid.assign(height, std::vector<Cell>(width, Cell(true)));
    visible.assign(height, std::vector<bool>(width, false));
    explored.assign(height, std::vector<bool>(width, false));

    generateObstacles();
    ensureConnectivity();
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
    const auto passableCells = findPassableCells();

    if (passableCells.empty()) {
        throw std::runtime_error("Field has noe passable cells");
    }

    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::queue<Point> bfsQueue;

    Point start = passableCells.front();
    bfsQueue.push(start);
    visited[start.y][start.x] = true;
    size_t reachableCount = 0;

    while (!bfsQueue.empty()) {
        Point current = bfsQueue.front();
        bfsQueue.pop();
        ++reachableCount;

        const Point neighbors[] = {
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
                                  const std::vector<std::vector<bool>>& visited) {
    for (const Point& point : passableCells) {
        if (!visited[point.y][point.x]) {
            const Point nearest = findNearestPassable(point, visited);
            carvePath(point, nearest);
        }
    }
}

Point Field::findNearestPassable(const Point& from,
    const std::vector<std::vector<bool>>& visited) {
    Point nearest = {-1, -1};
    int minDistance = std::numeric_limits<int>::max();

    for (int y = 0; y < static_cast<int>(height); ++y) {
        for (int x = 0; x < static_cast<int>(width); ++x) {
            if (!visited[y][x]) continue;

            const int distance = std::abs(from.x - x) + std::abs(from.y - y);

            if (distance < minDistance) {
                minDistance = distance;
                nearest = {x, y};
            }
        }
    }

    if (nearest == Point{-1, -1}) {
        throw std::logic_error("No reachable cells found");
    }

    return nearest;
}

void Field::carvePath(const Point& from, const Point& to) {
    Point current = from;

    while (current != to) {
        if (current.x < to.x) {
            ++current.x;
        } else if (current.x > to.x) {
            --current.x;
        } else if (current.y < to.y) {
            ++current.y;
        } else if (current.y > to.y) {
            --current.y;
        }

        Cell& cell = grid[current.y][current.x];

        if (!cell.isPassable()) {
            cell.setPassable(true);
            cell.setMovementCost(1);
        }
    }
}

void Field::generateStatuses(size_t count) {
    auto points = findPassableCells();
    if (count > points.size()) {
        throw std::invalid_argument("Too many status cells");
    }

    for (const auto& row : grid) {
        for (const Cell& cell : row) {
            if (cell.hasStatuses()) {
                throw std::logic_error("Statuses are already generated");
            }
        }
    }

    auto& randgen = RandomGenerator::getInstance();
    std::shuffle(points.begin(), points.end(), randgen.getGenerator());
    size_t itemCells = std::min(count, size_t{48});

    for (size_t i = 0; i < count; ++i) {
        const Point& point = points[i];
        Cell& cell = grid[point.y][point.x];

        if (i < itemCells) {
            cell.addStatusType(StatusType::ItemDrop);
            continue;
        }

        int statusCount = randgen.getInt(0, 5) == 0 ? 2 : 1;

        for (int j = 0; j < statusCount; ++j) {
            StatusType type = static_cast<StatusType>(randgen.getInt(
                static_cast<int>(StatusType::Slowdown),
                static_cast<int>(StatusType::Shield)
            ));

            cell.addStatusType(type);
        }
    }
}

bool Field::hasFreeSpawnCell(const Factory& factory) const {
    for (const Point& point : factory.getPotentialSpawnPoints()) {
        if (isPassable(point)) return true;
    }
    return false;
}

bool Field::preservesFactoryAccess(const Factory* candidate) const {
    std::vector<Point> occupiedPoints;

    if (candidate) {
        occupiedPoints = candidate->getOccupiedPoints();
    }
    
    const auto isFreeTerrain = [&](const Point& point) {
        if (!insideField(point)) return false;

        const Cell& cell = grid[point.y][point.x];

        if (!cell.isPassable() || cell.hasFactory()) return false;

        return std::find(occupiedPoints.begin(), occupiedPoints.end(), point) == occupiedPoints.end();
    };

    const auto hasAccess = [&](const Factory& factory) {
        for (const Point& point : factory.getPotentialSpawnPoints()) {
            if (isFreeTerrain(point)) {
                return true;
            }
        }
        return false;
    };

    if (candidate && !hasAccess(*candidate)) return false;

    for (const auto& factory : factories) {
        if (!hasAccess(*factory)) return false;
    }

    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    Point start{-1, -1};
    size_t freeCount = 0;

    for (int y = 0; y < static_cast<int>(height); ++y) {
        for (int x = 0; x < static_cast<int>(width); ++x) {
            const Point point{x, y};
            if (isFreeTerrain(point)) {
                start = point;
                ++freeCount;
            }
        }
    }

    if (freeCount == 0) return false;

    std::queue<Point> queue;

    queue.push(start);
    visited[start.y][start.x] = true;

    size_t reachableCount = 0;

    while (!queue.empty()) {
        const Point current = queue.front();
        queue.pop();
        ++reachableCount;

        const Point neighbors[] = {
            {current.x - 1, current.y},
            {current.x + 1, current.y},
            {current.x, current.y - 1},
            {current.x, current.y + 1}
        };

        for (const Point& point : neighbors) {
            if (isFreeTerrain(point) && !visited[point.y][point.x]) {
                visited[point.y][point.x] = true;
                queue.push(point);
            }
        }
    }

    return reachableCount == freeCount;
}

Point Field::findFactoryPlacement() const {
    std::vector<Point> potencialPoints;

    for (int y = 0; y < static_cast<int>(height) - 1; ++y) {
        for (int x = 0; x < static_cast<int>(width) - 1; ++x) {
            const Point position{x, y};
            Factory candidate(position);

            bool allPointsFree = true;

            for (const Point& point : candidate.getOccupiedPoints()) {
                if (!isPassable(point)) {
                    allPointsFree = false;
                    break;
                }
            }

            if (!allPointsFree) continue;
            if (!hasFreeSpawnCell(candidate)) continue;
            potencialPoints.push_back(position);
        }
    }

    auto& generator = RandomGenerator::getInstance().getGenerator();
    std::shuffle(potencialPoints.begin(), potencialPoints.end(), generator);

    for (const Point& position : potencialPoints) {
        Factory candidate(position);
        
        if (preservesFactoryAccess(&candidate)) {
            return position;
        }
    }

    return {-1, -1};
}

bool Field::addFactory(std::unique_ptr<Factory> factory) {
    if (!factory || !factory->isAlive()) return false;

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

void Field::removeFactory(Factory* factory) {
    if (!factory) return;

    const auto owner = std::find_if(factories.begin(), factories.end(),
    [factory](const auto& entry) { return entry.get() == factory; });

    if (owner == factories.end() || factory->isAlive()) return;

    const auto occupiedPoints = factory->getOccupiedPoints();

    for (const Point& point : occupiedPoints) {
        if (getFactoryAt(point) == factory) {
            grid[point.y][point.x].clearFactory();
        }
    }

    factories.erase(owner);
}


std::vector<Factory*> Field::getAllFactories() const {
    std::vector<Factory*> result;

    result.reserve(factories.size());

    for (const auto& factory : factories) {
        result.push_back(factory.get());
    }

    return result;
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
    for (auto& row : visible) {
        std::fill(row.begin(), row.end(), false);
    }

    for (int i = -radius; i <= radius; ++i) {
        for (int j = -radius; j <= radius; ++j) {
            if (std::abs(j) + std::abs(i) > radius) continue;

            const Point point{playerPosition.x + i, playerPosition.y + j};

            if (insideField(point)) {
                visible[point.y][point.x] = true;
                explored[point.y][point.x] = true;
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

void Field::setCellTerrain(const Point& point, bool passable, int movementCost) {
    validatePoint(point);

    if (!robots.empty() || !removedRobots.empty() || !factories.empty()) {
        throw std::logic_error("Cannot change terrain on populated field");
    }

    if (movementCost < 1 || movementCost > 3) {
        throw std::invalid_argument("Invalid movement cost");
    }

    Cell& cell = grid[point.y][point.x];

    if (cell.hasStatuses()) {
        throw std::logic_error("Cell already has statuses");
    }

    cell.setPassable(passable);
    cell.setMovementCost(movementCost);
}

void Field::addCellStatus(const Point& point, StatusType type) {
    validatePoint(point);

    if (!isPassable(point)) {
        throw std::invalid_argument("Invalid status position");
    }

    if (type < StatusType::Slowdown || type > StatusType::ItemDrop) {
        throw std::invalid_argument("Invalid cell status");
    }

    Cell& cell = grid[point.y][point.x];

    if (cell.getStatusCount() >= 2) {
        throw std::invalid_argument("Too many cell statuses");
    }

    cell.addStatusType(type);
}

bool Field::isLayoutValid() const {
    return preservesFactoryAccess(nullptr);
}

void Field::movePlayerTo(Field& target) {
    if (&target == this) {
        throw std::invalid_argument("Cannot move player to the same field");
    }

    auto isPlayer = [](const auto& robot) { return robot->getFaction() == Faction::Player; };

    auto current = std::find_if(robots.begin(), robots.end(), isPlayer);
    auto next = std::find_if(target.robots.begin(), target.robots.end(), isPlayer);

    if (current == robots.end() || !(*current)->isAlive()) {
        throw std::logic_error("Current field has no living player");
    }

    if (next == target.robots.end() || !(*next)->isAlive()) {
        throw std::logic_error("Target field has no starting player");
    }

    Point oldPosition = (*current)->getPosition();
    Point newPosition = (*next)->getPosition();

    if (getRobotAtPoint(oldPosition) != current->get() || target.getRobotAtPoint(newPosition) != next->get()) {
        throw std::logic_error("Invalid player position");
    }

    grid[oldPosition.y][oldPosition.x].clearRobot();
    (*current)->setPosition(newPosition);
    *next = std::move(*current);
    target.grid[newPosition.y][newPosition.x].setRobot(next->get());
    robots.erase(current);
}

FieldState Field::getState() const {
    FieldState state{};

    state.width = width;
    state.height = height;

    state.cells.resize(height);

    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            const Cell& cell = grid[y][x];

            state.cells[y].push_back(CellState{
                cell.isPassable(),
                cell.getMovementCost(),
                cell.getStatusTypes(),
                visible[y][x],
                explored[y][x]
            });
        }
    }

    for (const auto& robot : robots) {
        state.robots.push_back(robot->getState());
    }

    for (const auto& factory : factories) {
        state.factories.push_back(factory->getState());
    }

    return state;
}

void Field::restoreCells(const FieldState& state) {
    if (state.cells.size() != height) {
        throw std::invalid_argument("Invalid cells height");
    }

    for (size_t y = 0; y < height; y++) {
        if (state.cells[y].size() != width) {
            throw std::invalid_argument("Invalid cells width");
        }

        for (size_t x = 0; x < width; x++) {
            const CellState& cell = state.cells[y][x];
            Point point{static_cast<int>(x), static_cast<int>(y)};

            setCellTerrain(point, cell.passable, cell.movementCost);

            for (StatusType type : cell.statuses) {
                addCellStatus(point, type);
            }

            if (cell.visible && !cell.explored) {
                throw std::invalid_argument("Invalid visibility state");
            }

            visible[y][x] = cell.visible;
            explored[y][x] = cell.explored;
        }
    }
}

void Field::restoreFactories(const FieldState& state) {
    for (const FactoryState& factoryState : state.factories) {
        Point position = factoryState.position;

        if (!insideField(position) ||
            position.x >= static_cast<int>(width) - 1 ||
            position.y >= static_cast<int>(height) - 1) {
            throw std::invalid_argument("Invalid factory position");
        }

        auto factory = std::make_unique<Factory>(factoryState);

        for (const Point& point : factory->getOccupiedPoints()) {
            if (getCell(point).hasStatuses()) {
                throw std::invalid_argument("Status under factory");
            }
        }

        if (!addFactory(std::move(factory))) {
            throw std::invalid_argument("Failed to restore factory");
        }
    }
}

void Field::restoreRobots(const FieldState& state) {
    for (const RobotState& robotState : state.robots) {
        auto robot = std::make_unique<Robot>(robotState);

        if (!addRobot(std::move(robot))) {
            throw std::invalid_argument("Failed to restore robot");
        }
    }
}