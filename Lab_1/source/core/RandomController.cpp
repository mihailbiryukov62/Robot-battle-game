#include "core/RandomController.hpp"

RandomController::RandomController() {}

Command RandomController::getCommand(const Robot&, const Field&) {
    int randomIndex = RandomGenerator::getInstance().getInt(0, 4);
    return Command{Action::Move, static_cast<Direction>(randomIndex)};
}