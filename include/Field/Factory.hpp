#pragma once

#include "core/Point.hpp"
#include "Field/FactoryConfig.hpp"
#include "Field/FactoryState.hpp"
#include <vector>

class Field;

class Factory {
private:
    Point topLeftPosition;

    int currentHP;
    int maxHP;

    Rank initRankForSpawn;

    int spawnCooldown;
    int spawnCooldownMax;

    int spawnCount;
    int spawnsPerUpgrade;

    Rank getNextRank(Rank current) const;
public:
    Factory(const Point& position, const FactoryConfig& config = {});
    explicit Factory(const FactoryState& state);

    Point getPosition() const;

    int getCurrentHP() const;
    int getMaxHP() const;
    bool isAlive() const;
    void takeDamage(int damage);

    Rank getCurrentSpawnRank() const;

    int getSpawnCooldown() const;
    int getSpawnCooldowndMax() const;
    int getSpawnCount() const;
    int getSpawnPerUpgrade() const;

    std::vector<Point> getOccupiedPoints() const;
    std::vector<Point> getPotentialSpawnPoints() const;

    bool contains(const Point& point) const;
    bool isOnCooldown() const;
    bool isMaxRank() const;

    bool spawnRobot(Field& field);
    FactoryState getState() const;
};