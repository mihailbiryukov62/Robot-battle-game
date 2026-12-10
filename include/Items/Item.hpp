#pragma once

#include <string>
#include "Items/ItemState.hpp"

class Robot;

class IItem {
public:
    virtual ~IItem() = default;
    virtual ItemType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual void apply(Robot& target) = 0;
    virtual ItemState getState() const = 0;
};