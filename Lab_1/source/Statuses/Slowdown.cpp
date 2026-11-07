#include "Statuses/Slowdown.hpp"
#include "core/Robot.hpp"
#include <format>

Slowdown::Slowdown(int turns) : turns(turns) {}

StatusType Slowdown::getStatusType() const { return StatusType::Slowdown; }

std::string Slowdown::getName() const { return "Замедление"; }

std::string Slowdown::getDescription() const {
    return std::format("Ходов осталось: {}", turns);
}

void Slowdown::merge(const IStatus& other) {
    turns += static_cast<const Slowdown&>(other).turns;
}

void Slowdown::onTurnEnd(Robot&) {
    if (turns > 0) turns--;
}

bool Slowdown::canMove() const { return false; }
bool Slowdown::isExpired() const { return turns <= 0; }