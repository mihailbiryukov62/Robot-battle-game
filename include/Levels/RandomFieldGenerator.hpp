#pragma once

#include "core/Field.hpp"
#include "core/Spawner.hpp"
#include "core/DifficultyConfig.hpp"

class RandomFieldGenerator {
private:
    LevelConfig createConfig(size_t level, const DifficultyConfig& difficultyConfig) const;
    size_t getStatusCount(size_t level) const;

public:
    Field generateLevel(size_t level, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) const;
};