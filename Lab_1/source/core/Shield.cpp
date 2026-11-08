#include "Statuses/Shield.hpp"
#include <algorithm>
#include <format>

Shield::Shield(int absorb) : absorb(absorb) {}

StatusType Shield::getStatusType() const { return StatusType::Shield; }

std::string Shield::getName() const { return "Щит"; }

std::string Shield::getDescription() const {
    return std::format("Может заблокировать еще {} урона", absorb);
}

void Shield::merge(const IStatus& other) {
    absorb += static_cast<const Shield&>(other).absorb;
}

int Shield::modifyIncomingDamage(int damage) {
    int absorbed = std::min(absorb, damage);
    absorb -= absorbed;
    return damage - absorbed;
}

bool Shield::isExpired() const { return absorb <= 0; }