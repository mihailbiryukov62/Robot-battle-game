#include "Controllers/RandomController.hpp"
#include "core/RandomGenerator.hpp"
#include "Robots/Robot.hpp"
#include "Field/Field.hpp"

#include <vector>

Command RandomController::getCommand(
    const Robot& robot,
    const Field& field
) {
    auto& random = RandomGenerator::getInstance();

    const int chance = random.getInt(0, 99);

    if (chance < 15) {
        return Command{
            Action::Wait,
            Direction::Stop
        };
    }

    if (chance >= 85) {
        std::vector<Abilities> available;

        for (Abilities type : {
            Abilities::Heal,
            Abilities::Teleportation
        }) {
            const IAbility* ability =
                robot.getAbility(type);

            if (ability && ability->canUse(robot)) {
                available.push_back(type);
            }
        }

        if (!available.empty()) {
            const int index = random.getInt(
                0,
                static_cast<int>(available.size()) - 1
            );

            const Abilities type = available[index];

            const IAbility* ability =
                robot.getAbility(type);

            if (!ability->requiresTarget()) {
                return Command{
                    Action::UseAbility,
                    Direction::Stop,
                    type
                };
            }

            const Point position = robot.getPosition();
            const int range = ability->getRange();

            for (int attempt = 0; attempt < 15; ++attempt) {
                const Point target{
                    random.getInt(
                        position.x - range,
                        position.x + range
                    ),
                    random.getInt(
                        position.y - range,
                        position.y + range
                    )
                };

                if (field.isPassable(target)) {
                    return Command{
                        Action::UseAbility,
                        Direction::Stop,
                        type,
                        target
                    };
                }
            }

            return Command{
                Action::Wait,
                Direction::Stop
            };
        }
    }

    const Direction direction =
        static_cast<Direction>(
            random.getInt(
                static_cast<int>(Direction::Up),
                static_cast<int>(Direction::Left)
            )
        );

    return Command{
        Action::Move,
        direction
    };
}