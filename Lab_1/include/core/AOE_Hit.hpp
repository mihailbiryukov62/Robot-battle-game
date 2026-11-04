#pragma once
#include "Ability.hpp"

class AOE_Hit : public IAbility {
public:
    AOE_Hit() {} //чуть позже он может быть уже не по умолчанию

    std::string getName() const;
    int getEnergyCost() const;
    int getBaseCooldown() const {}; // уже не нужно, так как способности не имеют кд
    
    int getCurrentRange() const;

    // сюда можно добавить сеттер для range, чтобы увеличивать уровень способности

    bool canUse(const Robot& self) const;
    void useAbility(Robot& self) {}
    void useAbility(Robot& self, Field& field);
};