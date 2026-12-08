#include "core/InputHandler.hpp"
#include <stdexcept>
#include <iostream>
#include <termios.h>
#include <cstdio>

InputHandler::InputHandler() : terminalModified(false) {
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
    char c = getchar();

    if (c == EOF) {
        return Command{Action::Exit, Direction::Stop};
    }

    return charToCommand(c);
}

Command InputHandler::charToCommand(char c) const {
    switch (c) {
        case 'w': case 'W':
            return Command{Action::Move, Direction::Up};
        case 's': case 'S':
            return Command{Action::Move, Direction::Down};
        case 'd': case 'D':
            return Command{Action::Move, Direction::Right};
        case 'a': case 'A':
            return Command{Action::Move, Direction::Left};
        case ' ':
            return Command{Action::Wait, Direction::Stop};
        case 'q': case 'Q':
            return Command{Action::Exit, Direction::Stop};
        case 'r': case 'R':
            return Command{Action::CycleRenderMode, Direction::Stop};
        case '1':
            return Command{Action::UseAbility, Direction::Stop, Abilities::AOE_Hit};
        case '2':
            return Command{Action::UseAbility, Direction::Stop, Abilities::LongHit};
        case '3':
            return Command{Action::UseAbility, Direction::Stop, Abilities::Heal};
        case '4':
            return Command{Action::UseAbility, Direction::Stop, Abilities::Teleportation};
        case '5':
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::HealthPotion};
        case '6':
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::EnergyPotion};
        case '7':
            return Command{Action::UseItem, Direction::Stop, Abilities::None, {-1, -1}, ItemType::AttackBoost};
        case '\n':
            return Command{Action::ComfirmTarget, Direction::Stop};
        default:
            return Command{};
    }
}

void InputHandler::clearInputBuffer() {
    tcflush(STDIN_FILENO, TCIFLUSH);
}