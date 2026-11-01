#include "core/PlayerController.hpp"

PlayerController::PlayerController()
    : inputHandler() {}

Command PlayerController::getCommand(const Robot&, const Field&) {
    inputHandler.clearInputBuffer();
    return inputHandler.getNextCommand();
}