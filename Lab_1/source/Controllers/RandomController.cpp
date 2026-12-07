#include "Controllers/RandomController.hpp"
#include "core/RandomGenerator.hpp"
#include "core/Robot.hpp"
#include "core/Field.hpp"

constexpr int TELEPORT_RANGE = 5;

RandomController::RandomController() {}

Command RandomController::getCommand(const Robot& robot, const Field& field, InputHandler&) {
    int chance = RandomGenerator::getInstance().getInt(0, 99);

    if (chance < 15) { 
        return Command{Action::Wait, Direction::Stop}; 
    }
    else if (chance < 85) {
        Direction dir = static_cast<Direction>(RandomGenerator::getInstance().getInt(
            static_cast<int>(Direction::Up), static_cast<int>(Direction::Left)));
        return Command{Action::Move, dir};
    }
    else {
        Abilities abil = static_cast<Abilities>(RandomGenerator::getInstance().getInt(
            static_cast<int>(Abilities::Heal), static_cast<int>(Abilities::Teleportation)));
        
        if (abil == Abilities::Heal) {
            return Command{Action::UseAbility, Direction::Stop, abil};
        } else {
            const Point currentPos = robot.getPosition();
            bool isValidPoint = false;
            Point newPos;

            for (int tries = 0; tries < 15; ++tries) {
                int dx = RandomGenerator::getInstance().getInt(currentPos.x - TELEPORT_RANGE, currentPos.x + TELEPORT_RANGE);
                int dy = RandomGenerator::getInstance().getInt(currentPos.y - TELEPORT_RANGE, currentPos.y + TELEPORT_RANGE);
                newPos = Point{dx, dy};

                if (field.isPassable(newPos)) {
                    isValidPoint = true;
                    break;
                }
            }

            if (!isValidPoint) return Command{Action::Wait, Direction::Stop};

            return Command{Action::UseAbility, Direction::Stop, abil, newPos};
        }
    }
}