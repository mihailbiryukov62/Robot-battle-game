#include "Statuses/StatusCreator.hpp"
#include "Statuses/Slowdown.hpp"
#include "Statuses/Overload.hpp"
#include "Statuses/Burning.hpp"
#include "Statuses/Shield.hpp"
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