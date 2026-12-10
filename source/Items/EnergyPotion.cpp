#include "Items/EnergyPotion.hpp"
#include "Robots/Robot.hpp"
#include <format>

EnergyPotion::EnergyPotion(int energy) : energy(energy) {}

ItemType EnergyPotion::getType() const { return ItemType::EnergyPotion; }

std::string EnergyPotion::getName() const { return "Зелье энергии"; }

std::string EnergyPotion::getDescription() const {
    return std::format("Восстанавливает {} энергии", energy);
}

void EnergyPotion::apply(Robot& target) {
    target.restoreEnergy(energy);
}

ItemState EnergyPotion::getState() const { return ItemState{getType(), energy}; }