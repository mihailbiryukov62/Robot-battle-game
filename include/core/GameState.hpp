#pragma once

#include "GameLoopState.hpp"
#include <random>

struct GameState {
    size_t currentLevel;
    GameLoopState loop;
    std::mt19937 randomState;
};