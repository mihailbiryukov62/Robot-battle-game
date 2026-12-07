#include "Controllers/PlayerController.hpp"
#include "core/InputHandler.hpp"
#include "core/Robot.hpp"

PlayerController::PlayerController(InputHandler& input)
    : input(input), currentMode(Mode::Normal), cursor(nullptr), usingAbility(Abilities::None) {}

Command PlayerController::getCommand(
    const Robot& self,
    const Field& field
) {
    input.clearInputBuffer();

    const Command raw = input.getNextCommand();

    if (currentMode == Mode::Targetting) {
        switch (raw.type) {
            case Action::Move:
                cursor->move(raw.direction, field);

                return Command{
                    Action::CursorMove,
                    raw.direction
                };

            case Action::ComfirmTarget: {
                const Point target = cursor->getPosition();
                const Abilities ability = usingAbility;

                resetTargeting();

                return Command{
                    Action::UseAbility,
                    Direction::Stop,
                    ability,
                    target
                };
            }

            case Action::Exit:
                resetTargeting();
                return raw;

            case Action::CycleRenderMode:
                return raw;

            case Action::None:
                return raw;

            default:
                resetTargeting();

                return Command{
                    Action::CursorMove,
                    Direction::Stop
                };
        }
    }

    if (raw.type != Action::UseAbility) {
        if (raw.type == Action::ComfirmTarget) {
            return Command{
                Action::None,
                Direction::Stop
            };
        }

        return raw;
    }

    const IAbility* ability =
        self.getAbility(raw.ability);

    if (!ability ||
        !ability->canUse(self) ||
        !self.canUseAbility()) {
        return raw;
    }

    if (!ability->requiresTarget()) {
        return raw;
    }

    cursor = std::make_unique<Cursor>(
        self.getPosition(),
        ability->getRange(),
        raw.ability
    );

    currentMode = Mode::Targetting;
    usingAbility = raw.ability;

    return Command{
        Action::CursorMove,
        Direction::Stop
    };
}

bool PlayerController::isTargetting() const {
    return currentMode == Mode::Targetting;
}

Point PlayerController::getCursorPosition() const {
    if (cursor != nullptr) {
        return cursor->getPosition();
    }
    return Point{-1, -1};
}

int PlayerController::getCursorRadius() const {
    return cursor ? cursor->getRadius() : 0;
}

void PlayerController::resetTargeting() {
    currentMode = Mode::Normal;
    usingAbility = Abilities::None;
    cursor.reset();
}