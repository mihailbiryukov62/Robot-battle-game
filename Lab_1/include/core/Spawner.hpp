#pragma once

#include "core/RankConfig.hpp"
#include "core/FactoryConfig.hpp"
#include "core/Faction.hpp"
#include <memory>

class Field;
class Controller;
class InputHandler;

struct LevelConfig {
    int enemyCount = 2;
    int teammateCount = 1;
    Rank enemyRank = Rank::Scrapper;
    int factoryCount = 2;
    FactoryConfig factoryConfig;
};

class Spawner {
private:
    void spawnRobot(Field& field, Faction faction, Rank rank, std::unique_ptr<Controller> controller);
    void spawnFactory(Field& field, const FactoryConfig& config);

public:
    void populate(Field& field, const LevelConfig& config, InputHandler& input);
};