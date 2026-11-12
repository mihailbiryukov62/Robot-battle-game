#include "core/Heal.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"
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

int Heal::getModifiedValue() const {
    return HP;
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

void Heal::useAbility(Robot& self) {
    if (!self.spendEnergy(ENERGY_RATE)) return;

    int missing = self.getMaxHP() - self.getCurrentHP();
    int actualHeal = std::min(HP, missing);
    int excess = HP - actualHeal;

    self.heal(HP);

    if (excess > 0) {
        self.addStatus(std::make_unique<Shield>(excess));
    }
}