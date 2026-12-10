#include "Input/InputHandler.hpp"
#include <stdexcept>
#include <iostream>
#include <termios.h>
#include <cstdio>

InputHandler::InputHandler(const KeyBindings& bindings) : keyBindings(bindings), terminalModified(false) {
    disableBuffering();
}

InputHandler::~InputHandler() {
    restoreTerminalSetting();
}

void InputHandler::disableBuffering() {
    struct termios newSettings;
    
    if (tcgetattr(STDIN_FILENO, &originalTerminalSettings) != 0) {
        throw std::runtime_error("Failed to get terminal settings");
    }

    newSettings = originalTerminalSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);

    newSettings.c_cc[VMIN] = 1;
    newSettings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &newSettings) != 0) {
        throw std::runtime_error("Failed to set terminal settings");
    }

    terminalModified = true;
}

void InputHandler::restoreTerminalSetting() {
    if (terminalModified) {
        tcsetattr(STDIN_FILENO,TCSANOW, &originalTerminalSettings);
        terminalModified = false;
    }
}

Command InputHandler::getNextCommand() const {
    int c = readKey();

    if (c == EOF) {
        return Command{Action::Exit, Direction::Stop};
    }

    return charToCommand(c);
}

Command InputHandler::charToCommand(char c) const {
    KeyAction action;

    if (!keyBindings.findAction(c, action)) return Command{};

    switch (action) {
        case KeyAction::MoveUp:
            return Command{Action::Move, Direction::Up};
        
        case KeyAction::MoveDown:
            return Command{Action::Move, Direction::Down};

        case KeyAction::MoveLeft:
            return Command{Action::Move, Direction::Left};
        
        case KeyAction::MoveRight:
            return Command{Action::Move, Direction::Right};

        case KeyAction::Wait:
            return Command{Action::Wait};

        case KeyAction::AbilityAOE:
            return Command{Action::UseAbility, Direction::Stop, Abilities::AOE_Hit};

        case KeyAction::AbilityLongHit:
            return Command{Action::UseAbility, Direction::Stop, Abilities::LongHit};

        case KeyAction::AbilityHeal:
            return Command{Action::UseAbility, Direction::Stop, Abilities::Heal};

        case KeyAction::AbilityTeleportation:
            return Command{Action::UseAbility, Direction::Stop, Abilities::Teleportation};

        case KeyAction::ItemHealth:
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::HealthPotion};

        case KeyAction::ItemEnergy:
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::EnergyPotion};

        case KeyAction::ItemAttackBoost:
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::AttackBoost};

        case KeyAction::ConfirmTarget:
            return Command{Action::ComfirmTarget};

        case KeyAction::CycleRenderMode:
            return Command{Action::CycleRenderMode};

        case KeyAction::Save:
            return Command{Action::Save};

        case KeyAction::Load:
            return Command{Action::Load};

        case KeyAction::Exit:
            return Command{Action::Exit};
    }

    return Command{};
}

void InputHandler::clearInputBuffer() {
    tcflush(STDIN_FILENO, TCIFLUSH);
}

int InputHandler::readKey() const {
    return getchar();
}