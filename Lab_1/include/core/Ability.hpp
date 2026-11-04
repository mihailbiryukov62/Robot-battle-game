#pragma once
#include "AbilityTarget.hpp"
#include <string>

class Robot;
class Field;
struct Point;

class IAbility {
public:
    virtual ~IAbility() = default;
    virtual std::string getName() const = 0;
    virtual int getEnergyCost() const = 0;
    virtual int getBaseCooldown() const = 0;
    // virtual int getRange() const = 0; нужно не для всего, так что можно вынести в конкретную реализацию

    virtual bool canUse(const Robot& self) const = 0;

    virtual void useAbility(Robot& self) = 0; //для хилла
    virtual void useAbility(Robot& self, Field& field) = 0; //для всего остальное
};