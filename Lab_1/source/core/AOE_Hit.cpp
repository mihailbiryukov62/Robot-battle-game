#include "core/AOE_Hit.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"

std::string AOE_Hit::getName() const {
    return std::string("AOE_Hit");
}

int AOE_Hit::getEnergyCost() const {
    return 4;
}

int AOE_Hit::getCurrentRange() const {
    return 1;
}

bool AOE_Hit::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= 4;
}

void AOE_Hit::useAbility(Robot& self, Field& field) {
    if (!self.spendEnergy(4)) return;

    Point selfPos = self.getPosition();
    for (size_t y = selfPos.y - 1; y <= selfPos.y + 1; y++) {
        for (size_t x = selfPos.x - 1; x <= selfPos.x + 1; x++) {
            Robot* other = field.getRobotAtPoint(Point {x, y});
            if (other == nullptr || other->getFaction() != Faction::Enemy) continue;

            other->takeDamage(10);

            if (!other->isAlive()) {
                field.removeRobot(other);
                self.gainXP(other->getRewardXP());
            }
        }
    }
}

//здесь радиус=1 взят предварительно, далее при повышении ранга он будет увеличиваться
