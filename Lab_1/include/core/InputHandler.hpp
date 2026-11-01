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
    Command charToCommand(char c);

public:
    InputHandler();
    ~InputHandler();

    void clearInputBuffer();
    Command getNextCommand();
};