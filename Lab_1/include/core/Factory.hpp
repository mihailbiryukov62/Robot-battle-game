#pragma once
#include "Point.hpp"
#include "Faction.hpp"
#include "RankConfig.hpp"
#include <vector>

class Field;

class Factory {
private:
    Point topLeftPosition;

    Rank initRankForSpawn;
    Faction faction;
    int spawnCooldown;
    int spawnCooldownMax;

    int spawnCount;
    int spawnsPerUpgrade;

    Rank getNextRank(Rank current) const;
public:
    Factory(const Point& position, int cooldown, int spawnPerUpgrade = 3);

    Point getPosition() const;
    Rank getCurrentSpawnRank() const;
    int getSpawnCooldown() const;
    int getSpawnCooldondMax() const;
    int getSpawnCount() const;
    int getSpawnPerUpgrade() const;

    std::vector<Point> getOccupiedPoints() const;
    std::vector<Point> getPotentialSpawnPoints() const;

    bool contains(const Point& point) const;
    bool isOnCooldown() const;
    bool isMaxRank() const;

    bool spawnRobot(Field& field);
};