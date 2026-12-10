#include "Items/HealthPotion.hpp"
#include "Robots/Robot.hpp"
#include <format>

HealthPotion::HealthPotion(int heal) : heal(heal) {}

ItemType HealthPotion::getType() const { return ItemType::HealthPotion; }

std::string HealthPotion::getName() const { return "Зелье лечения"; }

std::string HealthPotion::getDescription() const {
    return std::format("Восстанавливает {} HP", heal);
}

void HealthPotion::apply(Robot& target) { target.heal(heal); }
ItemState HealthPotion::getState() const { return ItemState{getType(), heal}; }