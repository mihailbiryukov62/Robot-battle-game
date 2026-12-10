#include "Statuses/Slowdown.hpp"
#include "Robots/Robot.hpp"
#include <format>

Slowdown::Slowdown(int turns) : turns(turns) {}

StatusType Slowdown::getStatusType() const { return StatusType::Slowdown; }

std::string Slowdown::getName() const { return "Замедление"; }

std::string Slowdown::getDescription() const {
    return std::format("Ходов осталось: {}", turns);
}

void Slowdown::merge(const IStatus& other) {
    const auto* slowdown = dynamic_cast<const Slowdown*>(&other);

    if (!slowdown) {
        throw std::invalid_argument("Incompatible status type");
    }

    turns += slowdown->turns;
}

void Slowdown::onTurnEnd(Robot&) {
    if (turns > 0) turns--;
}

bool Slowdown::canMove() const { return turns <= 0; }
bool Slowdown::isExpired() const { return turns <= 0; }
StatusState Slowdown::getState() const { return StatusState{getStatusType(), 0, turns}; }