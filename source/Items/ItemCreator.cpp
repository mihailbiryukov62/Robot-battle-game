#include "Items/ItemCreator.hpp"
#include "Items/HealthPotion.hpp"
#include "Items/AttackBoost.hpp"
#include "Items/EnergyPotion.hpp"
#include "core/RandomGenerator.hpp"

std::unique_ptr<IItem> ItemCreator::createItem(ItemType type) const {
    switch (type) {
        case ItemType::HealthPotion:
            return std::make_unique<HealthPotion>(3);
        case ItemType::EnergyPotion:
            return std::make_unique<EnergyPotion>(3);
        case ItemType::AttackBoost:
            return std::make_unique<AttackBoost>(2, 3);
        default:
            return nullptr;
    }
}

ItemType ItemCreator::randomItemType() const {
    return static_cast<ItemType>(RandomGenerator::getInstance().getInt(
        static_cast<int>(ItemType::HealthPotion),
        static_cast<int>(ItemType::AttackBoost)));
}

std::unique_ptr<IItem> ItemCreator::restoreItem(const ItemState& state) const {
    if (state.value <= 0) {
        throw std::invalid_argument("Invalid item value");
    }

    switch (state.type) {
        case ItemType::HealthPotion:
            if (state.turns != 0) break;
            return std::make_unique<HealthPotion>(state.value);

        case ItemType::EnergyPotion:
            if (state.turns != 0) break;
            return std::make_unique<EnergyPotion>(state.value);

        case ItemType::AttackBoost:
            if (state.turns <= 0) break;
            return std::make_unique<AttackBoost>(state.value, state.turns);

        default:
            break;
    }

    throw std::invalid_argument("Invalid item state");
}