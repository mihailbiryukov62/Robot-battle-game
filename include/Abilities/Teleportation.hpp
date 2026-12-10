#pragma once
#include "Abilities/Ability.hpp"

class Teleportation : public IAbility {
private:
    int level = 1;
    int energyRate;
public:
    Teleportation();

    std::string getName() const override;
    std::string getCurrentState() const override;
    int getEnergyCost() const override;

    bool levelUp() override;
    int getCurrentLevel() const override;

    bool canUse(const Robot& self) const override;

    bool requiresTarget() const override;
    int getRange() const override;
    bool useAbility(Robot& self, Field& field, const Point& target) override;
};