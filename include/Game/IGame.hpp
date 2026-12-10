#pragma once

#include "Game/GameLoop.hpp"
#include "Game/GameState.hpp"

class IGame {
public:
    virtual ~IGame() = default;

    virtual size_t getCurrentLevel() const = 0;
    virtual const GameLoop& getLoop() const = 0;

    virtual LevelResult getResult() const = 0;
    virtual bool hasNextLevel() const = 0;

    virtual void advance() = 0;
    virtual void submitCommand(const Command& command) = 0;
    virtual void requestExit() = 0;
    virtual void startNextLevel() = 0;

    virtual bool canSave() const = 0;
    virtual GameState getState() const = 0;
};