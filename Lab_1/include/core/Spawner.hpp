#pragma once

#include "core/RankConfig.hpp"

class Field;

struct LevelConfig {
    int enemyCount = 2;
    int teammateCount = 1;
    Rank enemyRank = Rank::Scrapper;
    bool spawnFactory = true;
    int factoryCooldown = 15;
};

class Spawner {
public:
    static void populate(Field& field, const LevelConfig& config);
};