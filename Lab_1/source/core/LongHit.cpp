#include "core/LongHit.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"

std::string LongHit::getName() const {
    return std::string("LongHit");
}

int LongHit::getEnergyCost() const {
    return 5;
}

bool LongHit::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= 5;
}

void LongHit::useAbility(Robot& self, Field& field, const Point& point) {
    Robot* other = field.getRobotAtPoint(point);
    if (!other || other->getFaction() != Faction::Enemy) return;
    if (!self.spendEnergy(5)) return;

    other->takeDamage(10);
    if (!other->isAlive()) {
        field.removeRobot(other);
        self.gainXP(other->getRewardXP());
    }
}

//константы также будут вынесены попозже