#pragma once
#include "AbilityTarget.hpp"
#include "Point.hpp"
#include <string>

class Robot;
class Field;

class IAbility {
public:
    virtual ~IAbility() = default;
    virtual std::string getName() const = 0;
    virtual int getEnergyCost() const = 0;

    //возможно метод рудимент, потому что у меня есть уже корректный способ обработки
    //через bool трату энергии
    virtual bool canUse(const Robot& self) const = 0;

    virtual void useAbility(Robot& self) = 0; //для хилла
    virtual void useAbility(Robot& self, Field& field) = 0;
    virtual void useAbility(Robot& self, Field& field, const Point& point) = 0;

    // немножко поиграться с уровнями способностей
};