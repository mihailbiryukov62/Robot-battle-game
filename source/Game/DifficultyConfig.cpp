#include "Game/DifficultyConfig.hpp"
#include "core/RandomGenerator.hpp"

#include <algorithm>
#include <stdexcept>
#include <set>

DifficultyConfig::DifficultyConfig(Difficulty difficulty) : difficulty(difficulty) {
    generateModifiers();
}

DifficultyConfig::DifficultyConfig(Difficulty difficulty,
    const std::vector<GameModifier>& modifiers) :
    difficulty(difficulty), modifiers(modifiers)
{
    validateModifiers();
}

Difficulty DifficultyConfig::getDifficulty() const { return difficulty; }
const std::vector<GameModifier>& DifficultyConfig::getModifiers() const { return modifiers; }

bool DifficultyConfig::hasModifier(GameModifier modifier) const {
    return std::find(modifiers.begin(), modifiers.end(), modifier) != modifiers.end();
}

int DifficultyConfig::getRankBonus() const {
    switch (difficulty) {
        case Difficulty::Easy: return 0;
        case Difficulty::Normal: return 1;
        case Difficulty::Hard: return 2;
    }

    throw std::invalid_argument("Invalid difficulty");
}

int DifficultyConfig::getModifierCount() const { return getRankBonus(); }

Rank DifficultyConfig::getEnemyRank(Rank rank) const {
    if (rank < Rank::Scrapper || rank > Rank::Overlord) {
        throw std::invalid_argument("Invalid enemy rank");
    }

    int newRank = static_cast<int>(rank) + getRankBonus();
    newRank = std::min(newRank, static_cast<int>(Rank::Overlord));
    return static_cast<Rank>(newRank);
}

void DifficultyConfig::generateModifiers() {
    int count = getModifierCount();

    if (count == 0) return;

    std::vector<GameModifier> available = {
        GameModifier::SingleAbility,
        GameModifier::RandomStatus,
        GameModifier::KeepStatuses,
        GameModifier::NoAbilityUpgrade
    };

    auto& random = RandomGenerator::getInstance();
    std::shuffle(available.begin(), available.end(), random.getGenerator());

    for (int i = 0; i < count; i++) {
        modifiers.push_back(available[i]);
    }
}

void DifficultyConfig::validateModifiers() const {
    if (modifiers.size() != static_cast<size_t>(getModifierCount())) {
        throw std::invalid_argument("Invalid modifiers count");
    }

    std::set<GameModifier> used;

    for (GameModifier modifier : modifiers) {
        if (modifier < GameModifier::SingleAbility ||
            modifier > GameModifier::NoAbilityUpgrade) {
            throw std::invalid_argument("Invalid game modifier");
        }

        if (!used.insert(modifier).second) {
            throw std::invalid_argument("Duplicate game modifier");
        }
    }
}