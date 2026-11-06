#pragma once
#include "Ability.hpp"

class Teleportation : public IAbility {
private:
    int energyRate;
public:
    Teleportation();

    std::string getName() const;
    std::string getCurrentState() const;
    int getEnergyCost() const;

    int getModifiedValue() const;

    bool levelUp();
    int getCurrentLevel() const;

    bool canUse(const Robot& self) const;

    void useAbility(Robot& self) {}
    void useAbility(Robot& self, Field& field) {}
    void useAbility(Robot& self, Field& field, const Point& point);
};