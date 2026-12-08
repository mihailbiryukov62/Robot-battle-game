#pragma once
#include "Item.hpp"
#include <memory>

class ItemCreator {
public:
    std::unique_ptr<IItem> createItem(ItemType type) const;
    ItemType randomItemType() const;
};