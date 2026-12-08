#pragma once
#include "Item.hpp"

class AttackBoost : public IItem {
private:
    int bonus;
    int turns;
public:
    AttackBoost(int bonus, int turns);
    ItemType getType() const;
    std::string getName() const;
    std::string getDescription() const;
    int getHotkey() const;
    void apply(Robot& target);
};