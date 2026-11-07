#include "Statuses/Burning.hpp"
#include "core/Robot.hpp"
#include <format>

constexpr int BURN_DAMAGE = 1;

Burning::Burning(int turns) : turns(turns), damage(BURN_DAMAGE) {}

StatusType Burning::getStatusType() const { return StatusType::Burning; }

std::string Burning::getName() const { return "Горение"; }

std::string Burning::getDescription() const {
    return std::format("Урон горения: {}  Ходов осталось: {}", BURN_DAMAGE, turns);
}

void Burning::merge(const IStatus& other) {
    turns += static_cast<const Burning&>(other).turns;
}

void Burning::onTurnStart(Robot& target) {
    target.takeDamage(damage);
}

void Burning::onTurnEnd(Robot&) {
    if (turns > 0) turns--;
}

bool Burning::isExpired() const {
    return turns <= 0;
}