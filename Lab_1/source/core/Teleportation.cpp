#include "core/Teleportation.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include <format>

namespace {
    constexpr int BASE_ENERGY_RATE = 5;
    constexpr int RANGE = 5;
}

Teleportation::Teleportation() : energyRate(BASE_ENERGY_RATE) { level = 1; }

std::string Teleportation::getName() const {
    return std::string("Teleportation");
}

std::string Teleportation::getCurrentState() const {
    return std::format("Уровень: {}/3  Стоимость: {}  Радиус: {}", level, energyRate, RANGE);
}

int Teleportation::getEnergyCost() const {
    return energyRate;
}
int Teleportation::getModifiedValue() const {
    return energyRate;
}

bool Teleportation::levelUp() {
    if (level == 3) return false;
    level++;
    energyRate--;
    return true;
}

int Teleportation::getCurrentLevel() const {
    return level;
}

bool Teleportation::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= energyRate;
}

void Teleportation::useAbility(Robot& self, Field& field, const Point& point) {
    if (!field.isPassable(point)) return;
    if (!self.spendEnergy(energyRate)) return;

    field.moveRobot(&self, point);
}