#pragma once

#include "Statuses/StatusType.hpp"
#include "Items/ItemState.hpp"
#include <optional>

struct StatusState {
    StatusType type;
    int value = 0;
    int turns = 0;

    std::optional<ItemState> item;
};