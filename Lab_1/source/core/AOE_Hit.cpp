#include "core/AOE_Hit.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"
#include "Statuses/Overload.hpp"
#include <format>

namespace {
    constexpr int BASE_RANGE = 1;
    constexpr int ENERGY_RATE = 3;
    constexpr int DAMAGE = 2;
}

AOE_Hit::AOE_Hit() : range(BASE_RANGE) { level = 1; }

std::string AOE_Hit::getName() const {
    return std::string("AOE_Hit");
}

std::string AOE_Hit::getCurrentState() const {
    return std::format("Уровень: {}/3  Стоимость: {}  Радиус: {}  Урон: {}", level, ENERGY_RATE, range, DAMAGE);
}

int AOE_Hit::getEnergyCost() const {
    return ENERGY_RATE;
}

int AOE_Hit::getModifiedValue() const {
    return range;
}

bool AOE_Hit::levelUp() {
    if (level == 3) return false;
    level++;
    range++;
    return true;
}

int AOE_Hit::getCurrentLevel() const {
    return level;
}

bool AOE_Hit::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= ENERGY_RATE;
}

void AOE_Hit::useAbility(Robot& self, Field& field) {
    if (!self.spendEnergy(ENERGY_RATE)) return;

    Point selfPos = self.getPosition();
    for (size_t y = selfPos.y - range; y <= selfPos.y + range; y++) {
        for (size_t x = selfPos.x - range; x <= selfPos.x + range; x++) {
            Robot* other = field.getRobotAtPoint(Point {x, y});
            if (other == nullptr || other->getFaction() != Faction::Enemy) continue;

            other->takeDamage(DAMAGE);

            if (other->isAlive()) {
                other->addStatus(std::make_unique<Overload>());
            } else {
                const auto reward = other->getRewardXP();
                field.removeRobot(other);
                self.gainXP(reward);
            }
        }
    }
}