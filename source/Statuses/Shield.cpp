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
    const auto* shield = dynamic_cast<const Shield*>(&other);

    if (!shield) {
        throw std::invalid_argument("Incompatible status type");
    }

    absorb += shield->absorb;
}

int Shield::modifyIncomingDamage(int damage) {
    int absorbed = std::min(absorb, damage);
    absorb -= absorbed;
    return damage - absorbed;
}

bool Shield::isExpired() const { return absorb <= 0; }
StatusState Shield::getState() const { return StatusState{getStatusType(), absorb}; }