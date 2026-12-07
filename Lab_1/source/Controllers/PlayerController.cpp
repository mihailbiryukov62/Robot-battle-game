#include "Controllers/PlayerController.hpp"
#include "core/InputHandler.hpp"
#include "core/Robot.hpp"

PlayerController::PlayerController()
    : currentMode(Mode::Normal), cursor(nullptr), usingAbility(Abilities::None) {}

Command PlayerController::getCommand(const Robot& self, const Field& field, InputHandler& input) {
    input.clearInputBuffer();
    Command raw = input.getNextCommand();

    if (currentMode == Mode::Targetting) {
        if (raw.type == Action::Move) {
            cursor->move(raw.direction, field);
            return Command{Action::CursorMove, raw.direction};
        }
        
        if (raw.type == Action::ComfirmTarget) {
            currentMode = Mode::Normal;
            Abilities used = usingAbility;
            usingAbility = Abilities::None;
            return Command{Action::UseAbility, raw.direction, used, cursor->getPosition()};
        }

        if (raw.type == Action::CycleRenderMode || raw.type == Action::Exit) {
            return raw;
        }

        usingAbility = Abilities::None;
        currentMode = Mode::Normal;
        return {Action::Wait, Direction::Stop};
    }

    if (raw.type == Action::UseAbility && (raw.ability == Abilities::LongHit || raw.ability == Abilities::Teleportation)) {
        if (!self.canUseAbility()) return raw;

        IAbility* abil = self.getAbility(raw.ability);
        if (abil == nullptr) return {Action::Wait, Direction::Stop};
        int range = abil->getRange();

        if (abil && abil->canUse(self)) {
            currentMode = Mode::Targetting;
            usingAbility = raw.ability;
            cursor = std::make_unique<Cursor>(self.getPosition(), range, raw.ability);
            return Command{Action::CursorMove, Direction::Stop};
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
    return cursor ? cursor->getRadius() : 0;
}