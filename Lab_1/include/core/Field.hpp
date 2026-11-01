#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include "Cell.hpp"
#include "Point.hpp"
#include "Robot.hpp"
#include "Factory.hpp"
#include "RandomGenerator.hpp"

class Field {
private:
    size_t width, height;

    std::vector<std::vector<Cell>> grid;
    std::vector<std::vector<bool>> visible;
    std::vector<std::vector<bool>> explored;

    std::vector<std::vector<int>> robotID_grid;
    std::unordered_map<int, std::unique_ptr<Robot>> robots;
    std::unordered_map<int, Point> robotPositions;
    
    std::unique_ptr<Factory> factory;
    std::vector<std::vector<Factory*>> factoryGrid;

    bool insideField(const Point& position) const;
    void validatePoint(const Point& position) const; //надо ли?

    void generateObstacles();
    void ensureConnectivity();
    void connectIsolatedPoints(const std::vector<Point>& passableCells,
                                const std::vector<std::vector<bool>> visited);
    Point findNearestPassable(const Point& from, const std::vector<std::vector<bool>>& visited);
    void carvePath(const Point& from, const Point& to);

public:
    Field(size_t width, size_t height);

    size_t getWidth() const;
    size_t getHeight() const;
    const Cell getCell(const Point& point) const;
    bool isPassable(const Point& point) const;
    std::vector<Point> findPassableCells();

    Point getRobotPosition(int robotID) const;
    Robot* getRobotByID(int ID) const;
    Robot* getRobotAtPoint(const Point& point) const;
    const std::vector<Robot*> getAllRobots() const;
    bool addRobot(std::unique_ptr<Robot> newRobot, const Point& position);
    bool moveRobot(int robotID, const Point& to);
    const Robot* getPlayer() const;
    bool canRobotReach(int currentSpeed, const Point& targetPosition);
    Point findRobotPlacement();

    bool addFactory(std::unique_ptr<Factory> factory);
    Factory* getFactoryAt(const Point& point) const;
    Factory* getFactory() const;
    Point findFactoryPlacement() const;
    bool hasFreeSpawnCell(const Factory& factory) const;
    Point findSpawnPointForFactory(const Factory& factory) const;

    void updateVisibility(const Point& playerPosition, int radius);
    bool isVisible(const Point& point) const;
    bool isExplored(const Point& point) const;
};