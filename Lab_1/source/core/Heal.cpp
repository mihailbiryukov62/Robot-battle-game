#include "core/Heal.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"

std::string Heal::getName() const {
    return std::string("Heal");
}

int Heal::getEnergyCost() const {
    return 5;
}

int Heal::getBaseCooldown() const {
    return 8;
}

bool Heal::canUse(const Robot& self) const {
    return self.getCurrentAbilityCooldown() == 0 && self.getCurrentEnergy() >= 5;
}

void Heal::useAbility(Robot& self) {
    if (self.spendEnergy(5)) {
        self.heal(4);
    }
}

//понятное дело, что вынести константы еще надо