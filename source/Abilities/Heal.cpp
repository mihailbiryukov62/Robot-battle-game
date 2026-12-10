#include "Abilities/Heal.hpp"
#include "Robots/Robot.hpp"
#include "Field/Field.hpp"
#include "Statuses/Shield.hpp"
#include <format>

namespace {
    constexpr int ENERGY_RATE = 5;
    constexpr int BASE_HEAL = 3;
}

Heal::Heal() : HP(BASE_HEAL) { level = 1; }

std::string Heal::getName() const {
    return std::string("Heal");
}

std::string Heal::getCurrentState() const {
    return std::format("Уровень: {}/3  Стоимость: {}  Размер лечения: {}", level, ENERGY_RATE, HP);
}

int Heal::getEnergyCost() const {
    return ENERGY_RATE;
}

bool Heal::levelUp() {
    if (level == 3) return false;
    level++;
    HP++;
    return true;
}

int Heal::getCurrentLevel() const {
    return level;
}

bool Heal::canUse(const Robot& self) const {
    return self.getCurrentEnergy() >= ENERGY_RATE;
}

bool Heal::requiresTarget() const {
    return false;
}

int Heal::getRange() const {
    return 0;
}

bool Heal::useAbility(Robot& self, Field&, const Point&) {
    if (!self.spendEnergy(ENERGY_RATE)) return false;

    int missing = self.getMaxHP() - self.getCurrentHP();
    int actualHeal = std::min(HP, missing);
    int excess = HP - actualHeal;

    self.heal(HP);

    if (excess > 0) {
        self.addStatus(std::make_unique<Shield>(excess));
    }

    return true;
}