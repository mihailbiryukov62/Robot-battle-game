#include "Statuses/Burning.hpp"
#include "Robots/Robot.hpp"
#include <format>

namespace {
    constexpr int BURN_DAMAGE = 1;
}

Burning::Burning(int turns) : turns(turns), damage(BURN_DAMAGE) {}

StatusType Burning::getStatusType() const { return StatusType::Burning; }

std::string Burning::getName() const { return "Горение"; }

std::string Burning::getDescription() const {
    return std::format("Урон горения: {}  Ходов осталось: {}", damage, turns);
}

void Burning::merge(const IStatus& other) {
    const auto* burning = dynamic_cast<const Burning*>(&other);

    if (!burning) {
        throw std::invalid_argument("Incompatible status type");
    }

    turns += burning->turns;
}

void Burning::onTurnStart(Robot& target) {
    if (turns <= 0) return;
    target.takeDamage(damage);
    turns--;
}

bool Burning::isExpired() const {
    return turns <= 0;
}

StatusState Burning::getState() const { return StatusState{getStatusType(), 0, turns}; }