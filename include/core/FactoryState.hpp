#pragma once

#include "Point.hpp"
#include "RankConfig.hpp"

struct FactoryState {
    Point position;

    int currentHP;
    int maxHP;

    Rank spawnRank;

    int spawnCooldown;
    int spawnCooldownMax;

    int spawnCount;
    int spawnsPerUpgrade;
};