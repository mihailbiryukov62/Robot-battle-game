#pragma once
#include "Command.hpp"
#include <termios.h>
#include <unistd.h>

class InputHandler {
private:
    struct termios originalTerminalSettings;
    bool terminalModified;

    void disableBuffering();
    void restoreTerminalSetting();
    Command charToCommand(char c) const;

public:
    InputHandler();
    ~InputHandler();

    InputHandler(const InputHandler&) = delete;
    InputHandler& operator=(const InputHandler&) = delete;

    InputHandler(InputHandler&&) = delete;
    InputHandler& operator=(InputHandler&&) = delete;

    void clearInputBuffer();
    Command getNextCommand() const;
};