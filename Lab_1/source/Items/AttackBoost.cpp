#include "Items/AttackBoost.hpp"
#include "Statuses/AttackBuff.hpp"
#include "core/Robot.hpp"
#include <format>

AttackBoost::AttackBoost(int bonus, int turns) : bonus(bonus), turns(turns) {}

ItemType AttackBoost::getType() const { return ItemType::AttackBoost; }

std::string AttackBoost::getName() const { return "Усиление атаки"; }

std::string AttackBoost::getDescription() const {
    return std::format("+{} к атаке на {} ходов", bonus, turns);
}

int AttackBoost::getHotkey() const { return 7; }

void AttackBoost::apply(Robot& target) {
    target.addStatus(std::make_unique<AttackBuff>(bonus, turns));
}