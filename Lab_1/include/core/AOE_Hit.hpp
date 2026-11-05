#pragma once
#include "Ability.hpp"

class AOE_Hit : public IAbility {
public:
    AOE_Hit() {} //чуть позже он может быть уже не по умолчанию

    std::string getName() const;
    int getEnergyCost() const;
    int getCurrentRange() const;

    // сюда можно добавить сеттер для range, чтобы увеличивать уровень способности

    bool canUse(const Robot& self) const;
    void useAbility(Robot& self) {}
    void useAbility(Robot& self, Field& field);
    void useAbility(Robot& self, Field& field, const Point& target) {}
};