#pragma once

#include "KeyBindings.hpp"
#include "InputHandler.hpp"

class Application {
private:
    KeyBindings keyBindings;
    InputHandler inputHandler;

public:
    Application();
    void run();
};