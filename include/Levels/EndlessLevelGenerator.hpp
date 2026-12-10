#pragma once

#include "Levels/RandomFieldGenerator.hpp"

class EndlessLevelGenerator {
private:
    RandomFieldGenerator generator;

public:
    bool hasLevel(size_t level) const {
        return level > 0;
    }

    Field generateLevel(size_t level, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) const {
        return generator.generateLevel(level, difficultyConfig);
    }
};