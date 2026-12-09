#include "Statuses/AttackBuff.hpp"
#include <algorithm>
#include <format>

AttackBuff::AttackBuff(int bonus, int turns) : bonus(bonus), turns(turns) {}

StatusType AttackBuff::getStatusType() const { return StatusType::AttackBuff; }

std::string AttackBuff::getName() const { return "Усиление атаки"; }

std::string AttackBuff::getDescription() const {
    return std::format("+{} к атаке, ходов осталось: {}", bonus, turns);
}

int AttackBuff::modifyAttackPower(int base) const { return base + bonus; }

void AttackBuff::merge(const IStatus& other) {
    const auto* otherBuff = dynamic_cast<const AttackBuff*>(&other);

    if (!otherBuff) {
        throw std::invalid_argument("Incompatible status type");
    }

    bonus = std::max(bonus, otherBuff->bonus);
    turns = std::max(turns, otherBuff->turns);
}

void AttackBuff::onTurnEnd(Robot&) {
    if (turns > 0) turns--;
}

bool AttackBuff::isExpired() const { return turns <= 0; }

StatusState AttackBuff::getState() const { return StatusState{getStatusType(), bonus, turns}; }