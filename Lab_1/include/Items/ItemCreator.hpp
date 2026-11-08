#pragma once
#include "Item.hpp"
#include <memory>

std::unique_ptr<IItem> createItem(ItemType type);
std::string itemName(ItemType type);