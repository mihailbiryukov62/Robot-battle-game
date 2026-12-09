#include "Levels/RandomFieldGenerator.hpp"

#include <algorithm>
#include <stdexcept>

LevelConfig RandomFieldGenerator::createConfig(size_t level) const {
    LevelConfig config;

    size_t difficulty = std::min(level - 1, size_t{7});

    config.enemyCount = 2 + static_cast<int>(std::min(difficulty, size_t{6}));
    config.enemyRank = static_cast<Rank>(difficulty);

    config.factoryConfig.initialRank = config.enemyRank;

    return config;
}

size_t RandomFieldGenerator::getStatusCount(size_t level) const {
    size_t difficulty = std::min(level - 1, size_t{7});

    return 100 + difficulty * 20;
}

Field RandomFieldGenerator::generateLevel(size_t level) const {
    if (level == 0) {
        throw std::invalid_argument("Level number must be positive");
    }

    LevelConfig config = createConfig(level);

    Field field(20, 20);
    Spawner spawner;
    
    field.generateRandomTerrain();
    spawner.populate(field, config);

    field.generateStatuses(getStatusCount(level));

    return field;
}