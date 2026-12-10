#include "Levels/RandomFieldGenerator.hpp"

#include <algorithm>
#include <stdexcept>
#include <limits>

LevelConfig RandomFieldGenerator::createConfig(size_t level,
    const DifficultyConfig& difficultyConfig) const
{
    LevelConfig config;
    size_t difficulty = level - 1;

    config.enemyCount = 2 + static_cast<int>(std::min(difficulty, size_t{18}));
    config.enemyCount = std::min(20, config.enemyCount + difficultyConfig.getRankBonus());
    config.enemyRank = static_cast<Rank>(std::min(difficulty, size_t{7}));
    config.enemyRank = difficultyConfig.getEnemyRank(config.enemyRank);
    config.factoryConfig.initialRank = config.enemyRank;
    config.factoryConfig.cooldown = 15 - static_cast<int>(std::min(difficulty, size_t{12}));

    size_t hpBonus = std::min(difficulty, static_cast<size_t>(std::numeric_limits<int>::max() - 10));
    config.factoryConfig.maxHP = 10 + static_cast<int>(hpBonus);

    return config;
}

size_t RandomFieldGenerator::getStatusCount(size_t level) const {
    size_t difficulty = std::min(level - 1, size_t{9});
    return 100 + difficulty * 20;
}

Field RandomFieldGenerator::generateLevel(size_t level,
    const DifficultyConfig& difficultyConfig) const
{
    if (level == 0) {
        throw std::invalid_argument("Level number must be positive");
    }

    LevelConfig config = createConfig(level, difficultyConfig);

    Field field(20, 20);
    Spawner spawner;

    field.generateRandomTerrain();
    spawner.populate(field, config);

    field.generateStatuses(getStatusCount(level));

    return field;
}