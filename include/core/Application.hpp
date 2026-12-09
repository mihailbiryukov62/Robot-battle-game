#pragma once

#include "KeyBindings.hpp"
#include "InputHandler.hpp"
#include "LevelResult.hpp"

template<class LevelGenerator>
class Game;

class Application {
private:
    KeyBindings keyBindings;
    InputHandler inputHandler;

    template<class LevelGenerator>
    void runGame(LevelGenerator generator);

    template<class LevelGenerator>
    void playLevel(Game<LevelGenerator>& game);

    void drawMenu() const;

public:
    Application();
    void run();
};