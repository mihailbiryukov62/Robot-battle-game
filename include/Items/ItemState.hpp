#pragma once
#include "Items/ItemType.hpp"

struct ItemState {
    ItemType type;
    int value;
    int turns = 0;
};