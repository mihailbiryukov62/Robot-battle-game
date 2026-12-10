#pragma once

#include "core/Command.hpp"
#include "Input/KeyBindings.hpp"

#include <termios.h>
#include <unistd.h>

class InputHandler {
private:
    const KeyBindings& keyBindings;
    struct termios originalTerminalSettings;
    bool terminalModified;

    void disableBuffering();
    void restoreTerminalSetting();
    Command charToCommand(char c) const;

public:
    explicit InputHandler(const KeyBindings& bindings);
    ~InputHandler();

    InputHandler(const InputHandler&) = delete;
    InputHandler& operator=(const InputHandler&) = delete;

    InputHandler(InputHandler&&) = delete;
    InputHandler& operator=(InputHandler&&) = delete;

    void clearInputBuffer();
    Command getNextCommand() const;
    int readKey() const;
};