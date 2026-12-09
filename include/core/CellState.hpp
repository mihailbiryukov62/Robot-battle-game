#pragma once

#include "Statuses/StatusType.hpp"
#include <vector>

struct CellState {
    bool passable;
    int movementCost;

    std::vector<StatusType> statuses;

    bool visible;
    bool explored;
};