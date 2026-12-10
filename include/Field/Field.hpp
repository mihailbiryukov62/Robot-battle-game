#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include "Field/Cell.hpp"
#include "core/Point.hpp"
#include "Robots/Robot.hpp"
#include "Field/Factory.hpp"
#include "core/RandomGenerator.hpp"
#include "Statuses/StatusType.hpp"
#include "Field/FieldState.hpp"

class Field {
private:
    size_t width, height;

    std::vector<std::vector<Cell>> grid;
    std::vector<std::vector<bool>> visible;
    std::vector<std::vector<bool>> explored;

    std::vector<std::unique_ptr<Robot>> robots;
    std::vector<std::unique_ptr<Robot>> removedRobots;
    std::vector<std::unique_ptr<Factory>> factories;

    void validatePoint(const Point& position) const;

    void generateObstacles();
    void ensureConnectivity();
    void connectIsolatedPoints(const std::vector<Point>& passableCells,
                               const std::vector<std::vector<bool>>& visited);
    Point findNearestPassable(const Point& from, const std::vector<std::vector<bool>>& visited);
    void carvePath(const Point& from, const Point& to);

    bool preservesFactoryAccess(const Factory* candidate) const;
    void restoreCells(const FieldState& state);
    void restoreFactories(const FieldState& state);
    void restoreRobots(const FieldState& state);

public:
    Field(size_t width, size_t height);
    explicit Field(const FieldState& state);

    void generateRandomTerrain();
    void generateStatuses(size_t count);

    size_t getWidth() const;
    size_t getHeight() const;
    const Cell& getCell(const Point& point) const; 
    void removeCellStatusAt(const Point& point, int index);
    bool isPassable(const Point& point) const;
    bool insideField(const Point& position) const;
    std::vector<Point> findPassableCells() const;
    
    Robot* getRobotAtPoint(const Point& point) const;
    std::vector<Robot*> getAllRobots() const;
    bool addRobot(std::unique_ptr<Robot> newRobot);
    bool moveRobot(Robot* robot, const Point& to);
    void removeRobot(Robot* robot);
    void clearRemovedRobots();

    Robot* getPlayer() const;
    Point findRobotPlacement() const;

    bool addFactory(std::unique_ptr<Factory> factory);
    Factory* getFactoryAt(const Point& point) const;
    std::vector<Factory*> getAllFactories() const;
    void removeFactory(Factory* factory);
    Point findFactoryPlacement() const;
    bool hasFreeSpawnCell(const Factory& factory) const;
    Point findSpawnPointForFactory(const Factory& factory) const;

    void updateVisibility(const Point& playerPosition, int radius);
    bool isVisible(const Point& point) const;
    bool isExplored(const Point& point) const;

    void setCellTerrain(const Point& point, bool passable, int movementCost);
    void addCellStatus(const Point& point, StatusType type);
    bool isLayoutValid() const;

    void movePlayerTo(Field& target);
    FieldState getState() const;
};