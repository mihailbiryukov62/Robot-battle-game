#pragma once

#include "Game/GameLoopState.hpp"
#include "Game/DifficultyConfig.hpp"
#include <random>

struct GameState {
    size_t currentLevel;
    GameLoopState loop;
    std::mt19937 randomState;

    DifficultyConfig difficultyConfig{};
};