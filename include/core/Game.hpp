#pragma once

#include "GameLoop.hpp"
#include "GameState.hpp"
#include "RandomGenerator.hpp"
#include <limits>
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

    Game(LevelGenerator generator, const GameState& state) :
        generator(std::move(generator)), currentLevel(state.currentLevel), loop(state.loop)
    {
        if (!this->generator.hasLevel(currentLevel)) {
            throw std::invalid_argument("Invalid saved level");
        }
    }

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

    bool canSave() const {
        return !exited && loop.canSave();
    }

    GameState getState() const {
        if (!canSave()) {
            throw std::logic_error("Cannot save current game");
        }

        return GameState{currentLevel, loop.getState(), RandomGenerator::getInstance().getGenerator()};
    }

    bool hasNextLevel() const {
        return !exited && loop.getResult() == LevelResult::Victory &&
            currentLevel != std::numeric_limits<size_t>::max() &&
            generator.hasLevel(currentLevel + 1);
    }
};