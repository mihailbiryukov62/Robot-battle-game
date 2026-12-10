#include "Abilities/AOE_Hit.hpp"
#include "Robots/Robot.hpp"
#include "Field/Field.hpp"
#include "Statuses/Overload.hpp"
#include <format>
#include <vector>
#include <algorithm>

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

bool AOE_Hit::requiresTarget() const {
    return false;
}

int AOE_Hit::getRange() const {
    return range;
}

bool AOE_Hit::useAbility(Robot& self, Field& field, const Point&) {
    if (!self.spendEnergy(ENERGY_RATE)) return false;

    const Point selfPos = self.getPosition();

    std::vector<Factory*> affectedFactories;

    for (int y = selfPos.y - range; y <= selfPos.y + range; ++y) {
        for (int x = selfPos.x - range; x <= selfPos.x + range; ++x) {
            const Point point{x, y};

            if (!field.insideField(point)) continue;

            Robot* other = field.getRobotAtPoint(point);

            if (other && other->isAlive() && self.isEnemyOf(*other)) {
                other->takeDamage(DAMAGE);

                if (other->isAlive()) {
                    other->addStatus(std::make_unique<Overload>());
                } else {
                    const auto reward = other->getRewardXP();
                    field.removeRobot(other);
                    self.gainXP(reward);
                }
            }

            if (self.getFaction() == Faction::Enemy) continue;

            Factory* factory = field.getFactoryAt(point);

            if (factory != nullptr &&
                std::find(affectedFactories.begin(),
                          affectedFactories.end(),
                          factory) == affectedFactories.end()) {

                        affectedFactories.push_back(factory);
            }
        }
    }

    for (Factory* factory : affectedFactories) {
        factory->takeDamage(DAMAGE);

        if (!factory->isAlive()) {
            field.removeFactory(factory);
        }
    }

    return true;
}