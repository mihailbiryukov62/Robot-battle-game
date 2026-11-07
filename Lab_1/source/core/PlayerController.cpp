#include "core/PlayerController.hpp"
#include "core/Robot.hpp"

PlayerController::PlayerController()
    : inputHandler(), currentMode(Mode::Normal), cursor(nullptr), usingAbility(Abilities::None) {}

Command PlayerController::getCommand(const Robot& self, const Field& field) {
    inputHandler.clearInputBuffer();
    Command raw = inputHandler.getNextCommand();

    if (currentMode == Mode::Targetting) {
        if (raw.type == Action::Move) {
            cursor->move(raw.direction, field);
            return Command{Action::CursorMove, raw.direction};
        } else if (raw.type == Action::ComfirmTarget) {
            currentMode = Mode::Normal;
            Abilities used = usingAbility;
            usingAbility = Abilities::None;
            return Command{Action::UseAbility, raw.direction, used, cursor->getPosition()};
        }
        usingAbility = Abilities::None;
        currentMode = Mode::Normal;
        return {Action::Wait, Direction::Stop};

    } else {
        if (raw.type == Action::UseAbility && (raw.ability == Abilities::LongHit || raw.ability == Abilities::Teleportation)) {
            if (!self.canUseAbility()) { return raw; }
            IAbility* abil = self.getAbility(raw.ability);
            int range = raw.ability == Abilities::LongHit ? 3 : 5;

            if (abil && abil->canUse(self)) {
                currentMode = Mode::Targetting;
                usingAbility = raw.ability;
                cursor = std::make_unique<Cursor>(self.getPosition(), range, raw.ability);
                return {Action::CursorMove, Direction::Stop};
            }
        }
    }

    return raw;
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
    if (cursor != nullptr) {
        return 3; // убрать константу
    }
    return 0;
}

Command PlayerController::readMenuInput() const {
    return inputHandler.getNextCommand();
}