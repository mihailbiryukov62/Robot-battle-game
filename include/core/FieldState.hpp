#pragma once

#include "CellState.hpp"
#include "RobotState.hpp"
#include "FactoryState.hpp"

#include <vector>

struct FieldState {
    size_t width;
    size_t height;

    std::vector<std::vector<CellState>> cells;

    std::vector<RobotState> robots;
    std::vector<FactoryState> factories;
};