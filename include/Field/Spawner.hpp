#pragma once

#include "Robots/RankConfig.hpp"
#include "Field/FactoryConfig.hpp"
#include "Robots/Faction.hpp"
#include "core/Point.hpp"
#include <memory>

class Field;

struct LevelConfig {
    int enemyCount = 2;
    int teammateCount = 1;
    Rank enemyRank = Rank::Scrapper;
    int factoryCount = 2;
    FactoryConfig factoryConfig;
};

class Spawner {
private:
    void spawnRobot(Field& field, Faction faction, Rank rank);
    void spawnFactory(Field& field, const FactoryConfig& config);

public:
    void spawnRobot(Field& field, Faction faction, Rank rank, const Point& position);
    void spawnFactory(Field& field, const FactoryConfig& config, const Point& position);
    void populate(Field& field, const LevelConfig& config);
};