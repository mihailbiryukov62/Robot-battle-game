#pragma once
#include "Ability.hpp"

class Teleportation : public IAbility {
public:
    Teleportation() {}

    std::string getName() const;
    int getEnergyCost() const;

    bool canUse(const Robot& self) const;

    void useAbility(Robot& self) {}
    void useAbility(Robot& self, Field& field) {}
    void useAbility(Robot& self, Field& field, const Point& point);
};