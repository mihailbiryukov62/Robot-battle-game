#pragma once
#include "Item.hpp"

class EnergyPotion : public IItem {
private:
    int energy;
public:
    EnergyPotion(int energy);
    ItemType getType() const;
    std::string getName() const;
    std::string getDescription() const;
    int getHotkey() const;
    void apply(Robot& target);
};
