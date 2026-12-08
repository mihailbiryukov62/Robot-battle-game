#pragma once
#include <string>

class Robot;

enum class ItemType {
    None,
    HealthPotion,
    EnergyPotion,
    AttackBoost
};

class IItem {
public:
    virtual ~IItem() = default;
    virtual ItemType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual int getHotkey() const = 0;
    virtual void apply(Robot& target) = 0;
};