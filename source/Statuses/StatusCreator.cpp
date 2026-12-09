#include "Statuses/StatusCreator.hpp"
#include "Statuses/Slowdown.hpp"
#include "Statuses/Overload.hpp"
#include "Statuses/Burning.hpp"
#include "Statuses/Shield.hpp"
#include "Statuses/AttackBuff.hpp"
#include "Statuses/ItemDrop.hpp"
#include "Items/ItemCreator.hpp"
#include "core/RandomGenerator.hpp"

std::unique_ptr<IStatus> StatusCreator::createStatus(StatusType type) const {
    int value = RandomGenerator::getInstance().getInt(1, 3);
    switch (type) {
        case StatusType::Slowdown:
            return std::make_unique<Slowdown>(value);
        case StatusType::Overload:
            return std::make_unique<Overload>();
        case StatusType::Burning:
            return std::make_unique<Burning>(value);
        case StatusType::Shield:
            return std::make_unique<Shield>(value);
        default:
            return nullptr;
    }
}

std::unique_ptr<IStatus> StatusCreator::restoreStatus(const StatusState& state) const {
    if (state.type != StatusType::ItemDrop && state.item.has_value()) {
        throw std::invalid_argument("Unexpected item in status");
    }

    switch (state.type) {
        case StatusType::Slowdown:
            if (state.value != 0 || state.turns < 0) break;
            return std::make_unique<Slowdown>(state.turns);

        case StatusType::Burning:
            if (state.value != 0 || state.turns < 0) break;
            return std::make_unique<Burning>(state.turns);

        case StatusType::Shield:
            if (state.value < 0 || state.turns != 0) break;
            return std::make_unique<Shield>(state.value);

        case StatusType::Overload:
            if (state.turns != 0 || (state.value != 0 && state.value != 1)) break;
            return std::make_unique<Overload>(state.value == 1);

        case StatusType::AttackBuff:
            if (state.value <= 0 || state.turns < 0) break;
            return std::make_unique<AttackBuff>(state.value, state.turns);

        case StatusType::ItemDrop: {
            if (state.turns != 0) break;

            if (state.value == 1 && !state.item) {
                return std::make_unique<ItemDrop>(nullptr, true);
            }

            if (state.value == 0 && state.item) {
                ItemCreator creator;
                auto item = creator.restoreItem(*state.item);
                return std::make_unique<ItemDrop>(std::move(item));
            }

            break;
        }

        default:
            break;
    }

    throw std::invalid_argument("Invalid status state");
}