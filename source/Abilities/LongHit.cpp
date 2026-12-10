#include "Abilities/LongHit.hpp"
#include "Robots/Robot.hpp"
#include "Field/Field.hpp"
#include "Statuses/Burning.hpp"
#include <format>
#include <cstdlib>

namespace {
    constexpr int RANGE = 3;
    constexpr int ENERGY_RATE = 4;
    constexpr int DAMAGE = 3;
    constexpr int BURNING_TURNS = 2;
}

LongHit::LongHit() : damage(DAMAGE) { level = 1; }

std::string LongHit::getName() const {
    return std::string("LongHit");
}

std::string LongHit::getCurrentState() const {
    return std::format("Уровень: {}/3  Стоимость: {}  Радиус: {}  Урон: {}", level, ENERGY_RATE, RANGE, damage);
}

int LongHit::getEnergyCost() const {
    return ENERGY_RATE;
}

bool LongHit::levelUp() {
    if (level == 3) return false;
    level++;
    damage++;
    return true;
}

int LongHit::getCurrentLevel() const {
    return level;
}

bool LongHit::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= ENERGY_RATE;
}

bool LongHit::requiresTarget() const {
    return true;
}

int LongHit::getRange() const {
    return RANGE;
}

bool LongHit::useAbility(Robot& self, Field& field, const Point& point) {
    if (!field.insideField(point)) return false;

    const Point position = self.getPosition();

    if (std::abs(position.x - point.x) > RANGE ||
        std::abs(position.y - point.y) > RANGE) {
        return false;
    }

    Robot* other = field.getRobotAtPoint(point);

    if (other != nullptr) {
        if (!other->isAlive() || !self.isEnemyOf(*other)) return false;

        if (!self.spendEnergy(ENERGY_RATE)) return false;

        other->takeDamage(damage);

        if (other->isAlive()) {
            other->addStatus(std::make_unique<Burning>(BURNING_TURNS));
        } else {
            const auto reward = other->getRewardXP();
            field.removeRobot(other);
            self.gainXP(reward);
        }

        return true;
    }

    Factory* factory = field.getFactoryAt(point);

    if (factory == nullptr || !factory->isAlive() || self.getFaction() == Faction::Enemy) {
        return false;
    }

    if (!self.spendEnergy(ENERGY_RATE)) return false;

    factory->takeDamage(damage);

    if (!factory->isAlive()) {
        field.removeFactory(factory);
    }

    return true;
}