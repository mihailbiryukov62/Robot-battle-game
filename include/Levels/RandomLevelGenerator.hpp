#pragma once

#include "Levels/RandomFieldGenerator.hpp"
#include <stdexcept>

template<size_t LevelCount>
class RandomLevelGenerator {
private:
    RandomFieldGenerator generator;

public:
    static_assert(LevelCount > 0, "Level count must be positive");//надо проверить на этапе компиляции

    bool hasLevel(size_t level) const {
        return level > 0 && level <= LevelCount;
    }

    Field generateLevel(size_t level, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) const {
        if (!hasLevel(level)) {
            throw std::out_of_range("Invalid level number");
        }

        return generator.generateLevel(level, difficultyConfig);
    }
};