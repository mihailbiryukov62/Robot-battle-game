#pragma once
#include "Abilities/AbilityTarget.hpp"
#include "core/Point.hpp"
#include <string>

class Robot;
class Field;

class IAbility {
public:
    virtual ~IAbility() = default;
    virtual std::string getName() const = 0;
    virtual std::string getCurrentState() const = 0;
    virtual int getEnergyCost() const = 0;

    virtual bool levelUp() = 0;
    virtual int getCurrentLevel() const = 0;

    virtual bool canUse(const Robot& self) const = 0;

    virtual bool requiresTarget() const = 0;
    virtual int getRange() const = 0;
    virtual bool useAbility(Robot& self, Field& field, const Point& point) = 0;
};