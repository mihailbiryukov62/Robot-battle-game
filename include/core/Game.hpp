#pragma once

#include "GameLoop.hpp"
#include <stdexcept>
#include <utility>

template<class LevelGenerator>
class Game {
private:
    LevelGenerator generator;
    size_t currentLevel = 1;
    GameLoop loop;
    bool exited = false;

public:
    explicit Game(LevelGenerator generator) : 
    generator(std::move(generator)), loop(this->generator.generateLevel(currentLevel)) {}

    size_t getCurrentLevel() const { return currentLevel; }
    const GameLoop& getLoop() const { return loop; }

    bool hasNextLevel() const {
        return !exited && loop.getResult() == LevelResult::Victory &&
               generator.hasLevel(currentLevel + 1);
    }

    LevelResult getResult() const {
        if (exited) return LevelResult::Exit;
        if (hasNextLevel()) return LevelResult::Running;
        return loop.getResult();
    }

    void advance() { loop.advance(); }
    void submitCommand(const Command& command) { loop.submitCommand(command); }

    void requestExit() {
        if (getResult() != LevelResult::Running) return;
        exited = true;
        loop.requestExit();
    }

    void startNextLevel() {
        if (!hasNextLevel()) throw std::logic_error("next level is not available");
        loop.startNextLevel(generator.generateLevel(currentLevel + 1));
        currentLevel++;
    }
};