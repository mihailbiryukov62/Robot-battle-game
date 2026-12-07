#include "Statuses/Overload.hpp"


Overload::Overload() : active(true) {}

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

bool Overload::isExpired() const {
    return !active;
}