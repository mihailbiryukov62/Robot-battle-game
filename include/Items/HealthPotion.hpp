#pragma once
#include "Items/Item.hpp"

class HealthPotion : public IItem {
private:
    int heal;
public:
    HealthPotion(int heal);
    ItemType getType() const;
    std::string getName() const;
    std::string getDescription() const;
    void apply(Robot& target);
    ItemState getState() const override;
};