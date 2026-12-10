#pragma once

#include "KeyBindings.hpp"
#include "InputHandler.hpp"
#include "IGame.hpp"
#include "SaveManager.hpp"
#include "DifficultyConfig.hpp"
#include <memory>
#include <optional>

class Application {
private:
    struct Session {
        GameMode mode;
        std::vector<std::string> levelFiles;
        std::unique_ptr<IGame> game;
    };

    KeyBindings keyBindings;
    InputHandler inputHandler;
    SaveManager saveManager;

    void runGame(Session session);
    std::optional<Session> playLevel(Session& session);

    Session loadSession();
    void saveSession(const Session& session);

    void drawMenu() const;
    std::optional<Difficulty> chooseDifficulty();
    void drawDifficulty(const GameLoop& loop) const;

public:
    Application();
    void run();
};