#pragma once

#include "GameMode.hpp"
#include "GameState.hpp"
#include <string>
#include <vector>

struct SaveState {
    GameMode mode;
    std::vector<std::string> levelFiles;
    GameState game;
};