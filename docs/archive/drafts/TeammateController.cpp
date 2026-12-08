#include "TeammateController.hpp"
#include <random>

static std::mt19937& getRandomGenerator() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    return gen;
}

TeammateController::TeammateController() {}

Command TeammateController::getCommand(const Robot& self, const Field& field) {
    std::uniform_int_distribution<> dist(0, 4);
    int randomIndex = dist(getRandomGenerator());
    return Command{Action::Move, static_cast<Direction>(randomIndex)};
}