#pragma once

#include "Robots/RankConfig.hpp"
#include <stdexcept>

struct FactoryConfig {
    int maxHP = 10;
    int cooldown = 15;
    int spawnsPerUpgrade = 3;

    Rank initialRank = Rank::Scrapper;

    void validate() const {
        if (maxHP <= 0) {
            throw std::invalid_argument("Factory HP must be positive");
        }

        if (cooldown < 0) {
            throw std::invalid_argument("Factory cooldown cannot be negative");
        }

        if (spawnsPerUpgrade <= 0) {
            throw std::invalid_argument("Spawns per upgrade must be positive");
        }

        if (initialRank < Rank::Scrapper || initialRank > Rank::Overlord) {
            throw std::invalid_argument("Invalied factory spawn rank");
        }
    }
};