#pragma once
#include "Ability.hpp"

class Robot;
class Field;
struct Point;

class Heal : public IAbility {
public:
    //Heal() {}

    std::string getName() const;
    int getEnergyCost() const;

    bool canUse(const Robot& self) const;
    void useAbility(Robot& self);
    void useAbility(Robot& self, Field& field) {}
    void useAbility(Robot& self, Field& field, const Point& target) {}
};