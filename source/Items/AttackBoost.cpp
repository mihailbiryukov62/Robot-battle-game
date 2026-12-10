#include "Items/AttackBoost.hpp"
#include "Statuses/AttackBuff.hpp"
#include "Robots/Robot.hpp"
#include <format>

AttackBoost::AttackBoost(int bonus, int turns) : bonus(bonus), turns(turns) {}

ItemType AttackBoost::getType() const { return ItemType::AttackBoost; }

std::string AttackBoost::getName() const { return "Усиление атаки"; }

std::string AttackBoost::getDescription() const {
    return std::format("+{} к атаке на {} ходов", bonus, turns);
}

void AttackBoost::apply(Robot& target) {
    target.addStatus(std::make_unique<AttackBuff>(bonus, turns));
}

ItemState AttackBoost::getState() const { return ItemState{getType(), bonus, turns}; }