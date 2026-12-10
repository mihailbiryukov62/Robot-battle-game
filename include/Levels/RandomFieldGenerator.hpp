#pragma once

#include "Field/Field.hpp"
#include "Field/Spawner.hpp"
#include "Game/DifficultyConfig.hpp"

class RandomFieldGenerator {
private:
    LevelConfig createConfig(size_t level, const DifficultyConfig& difficultyConfig) const;
    size_t getStatusCount(size_t level) const;

public:
    Field generateLevel(size_t level, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) const;
};