#pragma once
#include "Items/Item.hpp"

class EnergyPotion : public IItem {
private:
    int energy;
public:
    EnergyPotion(int energy);
    ItemType getType() const;
    std::string getName() const;
    std::string getDescription() const;
    void apply(Robot& target);
    ItemState getState() const override;
};
