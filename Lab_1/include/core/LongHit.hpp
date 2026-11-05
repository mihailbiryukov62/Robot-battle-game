#pragma once
#include "Ability.hpp"

class LongHit : public IAbility {
public:
    LongHit() {}

    std::string getName() const;
    int getEnergyCost() const;
    
    bool canUse(const Robot& self) const;
    void useAbility(Robot& self) {}
    void useAbility(Robot& self, Field& field) {}
    void useAbility(Robot& self, Field& field, const Point& point);
};