#include "Items/EnergyPotion.hpp"
#include "core/Robot.hpp"
#include <format>

EnergyPotion::EnergyPotion(int energy) : energy(energy) {}

ItemType EnergyPotion::getType() const { return ItemType::EnergyPotion; }

std::string EnergyPotion::getName() const { return "Зелье энергии"; }

std::string EnergyPotion::getDescription() const {
    return std::format("Восстанавливает {} энергии", energy);
}

int EnergyPotion::getHotkey() const { return 6; }

void EnergyPotion::apply(Robot& target) {
    target.restoreEnergy(energy);
}