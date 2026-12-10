#pragma once

#include "Game/GameMode.hpp"
#include "Game/GameState.hpp"
#include <string>
#include <vector>

struct SaveState {
    GameMode mode;
    std::vector<std::string> levelFiles;
    GameState game;
};