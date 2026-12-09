#pragma once

#include "KeyBindings.hpp"
#include "InputHandler.hpp"
#include "LevelResult.hpp"

class GameLoop;

class Application {
private:
    KeyBindings keyBindings;
    InputHandler inputHandler;

    LevelResult playLevel(GameLoop& game);

public:
    Application();
    void run();
};