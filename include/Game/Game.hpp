#pragma once

#include "Game/GameLoop.hpp"
#include "Game/GameState.hpp"
#include "core/RandomGenerator.hpp"
#include "Game/DifficultyConfig.hpp"
#include "Game/IGame.hpp"
#include <limits>
#include <stdexcept>
#include <utility>

template<class LevelGenerator>
class Game : public IGame{
private:
    LevelGenerator generator;
    DifficultyConfig difficultyConfig;
    size_t currentLevel = 1;
    GameLoop loop;
    bool exited = false;

public:
    Game(LevelGenerator generator, const DifficultyConfig& difficultyConfig = DifficultyConfig{}) :
    generator(std::move(generator)), difficultyConfig(difficultyConfig),
    loop(this->generator.generateLevel(currentLevel, this->difficultyConfig), this->difficultyConfig) {}

    Game(LevelGenerator generator, const GameState& state) :
    generator(std::move(generator)), difficultyConfig(state.difficultyConfig),
    currentLevel(state.currentLevel), loop(state.loop, difficultyConfig) {
        if (!this->generator.hasLevel(currentLevel)) {
            throw std::invalid_argument("Invalid saved level");
        }
    }

    size_t getCurrentLevel() const override { return currentLevel; }
    const GameLoop& getLoop() const override { return loop; }

    LevelResult getResult() const override {
        if (exited) return LevelResult::Exit;
        if (hasNextLevel()) return LevelResult::Running;
        return loop.getResult();
    }

    void advance() override { loop.advance(); }
    void submitCommand(const Command& command) override { loop.submitCommand(command); }

    void requestExit() override {
        if (getResult() != LevelResult::Running) return;
        exited = true;
        loop.requestExit();
    }

    void startNextLevel() override {
        if (!hasNextLevel()) {
            throw std::logic_error("next level is not available");
        }

        loop.startNextLevel(generator.generateLevel(currentLevel + 1, difficultyConfig));
        currentLevel++;
    }

    bool canSave() const override {
        return !exited && loop.canSave();
    }

    GameState getState() const override {
        if (!canSave()) {
            throw std::logic_error("Cannot save current game");
        }

        return GameState{currentLevel, loop.getState(),
            RandomGenerator::getInstance().getGenerator(), difficultyConfig};
    }

    bool hasNextLevel() const override {
        return !exited && loop.getResult() == LevelResult::Victory &&
            currentLevel != std::numeric_limits<size_t>::max() &&
            generator.hasLevel(currentLevel + 1);
    }
};