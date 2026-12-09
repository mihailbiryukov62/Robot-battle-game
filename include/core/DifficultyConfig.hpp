#pragma once

#include "Difficulty.hpp"
#include "GameModifier.hpp"
#include "RankConfig.hpp"
#include <vector>

class DifficultyConfig {
private:
    Difficulty difficulty;
    std::vector<GameModifier> modifiers;

    void validateModifiers() const;
    void generateModifiers();

public:
    explicit DifficultyConfig(Difficulty difficulty = Difficulty::Easy);
    DifficultyConfig(Difficulty difficulty, const std::vector<GameModifier>& modifiers);

    Difficulty getDifficulty() const;
    const std::vector<GameModifier>& getModifiers() const;

    bool hasModifier(GameModifier modifier) const;

    int getRankBonus() const;
    int getModifierCount() const;

    Rank getEnemyRank(Rank rank) const;
};