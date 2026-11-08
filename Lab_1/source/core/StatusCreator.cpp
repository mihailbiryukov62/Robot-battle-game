#include "Statuses/StatusCreator.hpp"
#include "Statuses/Slowdown.hpp"
#include "Statuses/Overload.hpp"
#include "Statuses/Burning.hpp"
#include "Statuses/Shield.hpp"
#include "core/RandomGenerator.hpp"

std::unique_ptr<IStatus> createDefaultStatus(StatusType type) {
    int value = RandomGenerator::getInstance().getInt(1, 3);
    switch (type) {
        case StatusType::Slowdown: return std::make_unique<Slowdown>(value);
        case StatusType::Overload: return std::make_unique<Overload>();
        case StatusType::Burning: return std::make_unique<Burning>(value);
        case StatusType::Shield: return std::make_unique<Shield>(value);
    }
    return nullptr;
}

std::string statusName(StatusType type) {
    switch (type) {
        case StatusType::Slowdown: return "Замедление";
        case StatusType::Overload: return "Перегрузка";
        case StatusType::Burning:  return "Горение";
        case StatusType::Shield:   return "Щит";
    }
    return "?";
}