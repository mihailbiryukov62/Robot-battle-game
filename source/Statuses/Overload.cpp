#include "Statuses/Overload.hpp"


Overload::Overload(bool active) : active(active) {}

StatusType Overload::getStatusType() const { return StatusType::Overload; }

std::string Overload::getName() const { return "Перегрузка"; }

std::string Overload::getDescription() const {
    return "Перегрузка! Применение следующей способности заблокировано!";
}

void Overload::merge(const IStatus&) {}

bool Overload::canUseAbility() const {
    return !active;
}

void Overload::onAbilityAttempt(Robot&) { active = false; }

bool Overload::isExpired() const { return !active; }
StatusState Overload::getState() const { return StatusState{getStatusType(), active ? 1 : 0}; }