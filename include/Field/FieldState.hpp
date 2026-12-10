#pragma once

#include "Field/CellState.hpp"
#include "Robots/RobotState.hpp"
#include "Field/FactoryState.hpp"

#include <vector>

struct FieldState {
    size_t width;
    size_t height;

    std::vector<std::vector<CellState>> cells;

    std::vector<RobotState> robots;
    std::vector<FactoryState> factories;
};