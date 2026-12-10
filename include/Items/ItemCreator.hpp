#pragma once
#include "Items/Item.hpp"
#include <memory>

class ItemCreator {
public:
    std::unique_ptr<IItem> createItem(ItemType type) const;
    ItemType randomItemType() const;
    std::unique_ptr<IItem> restoreItem(const ItemState& state) const;
};