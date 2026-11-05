#include "core/Teleportation.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"

std::string Teleportation::getName() const {
    return std::string("Teleportation");
}

int Teleportation::getEnergyCost() const {
    return 3;
}

bool Teleportation::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= 3;
}

void Teleportation::useAbility(Robot& self, Field& field, const Point& point) {
    if (!field.isPassable(point)) return;
    if (!self.spendEnergy(3)) return;

    field.moveRobot(&self, point);
}