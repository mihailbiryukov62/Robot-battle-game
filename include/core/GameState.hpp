#pragma once

#include "GameLoopState.hpp"
#include "DifficultyConfig.hpp"
#include <random>

struct GameState {
    size_t currentLevel;
    GameLoopState loop;
    std::mt19937 randomState;

    DifficultyConfig difficultyConfig{};
};