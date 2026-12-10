#include "Abilities/Teleportation.hpp"
#include "Field/Field.hpp"
#include "Robots/Robot.hpp"
#include <format>
#include <cstdlib>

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

bool Teleportation::requiresTarget() const {
    return true;
}

int Teleportation::getRange() const {
    return RANGE;
}

bool Teleportation::useAbility(Robot& self, Field& field, const Point& point) {
    if (!self.isAlive()) return false;
    if (!field.insideField(point)) return false;

    const Point& position = self.getPosition();

    if (std::abs(point.x - position.x) > getRange() ||
        std::abs(point.y - position.y) > getRange()) {
        return false;
    }

    if (!field.isPassable(point)) return false;
    if (!canUse(self)) return false;

    if (!field.moveRobot(&self, point)) return false;
    self.spendEnergy(energyRate);
    return true;
}