#pragma once

enum class Rank {
    Scrapper,
    Striker,
    Defender,
    Gladiator,
    Destroyer,
    Warlord,
    Titan,
    Overlord
};

struct RankData{
    int maxHP;
    int attackPower;
    int maxEnergy;
    int speed;

    int requiredXP;
    int rewardXP;
};

constexpr RankData RANK_TABLE[] = {
    RankData{ // Scrapper
        .maxHP = 10,
        .attackPower = 2,
        .maxEnergy = 5,
        .speed = 3,
        .requiredXP = 10,
        .rewardXP = 10
    },
    RankData{ // Stricker
        .maxHP = 12,
        .attackPower = 2,
        .maxEnergy = 6,
        .speed = 3,
        .requiredXP = 20,
        .rewardXP = 20
    },
    RankData{ //Defender
        .maxHP = 15,
        .attackPower = 3,
        .maxEnergy = 7,
        .speed = 4,
        .requiredXP = 35,
        .rewardXP = 35
    },
    RankData{ //Gladiator
        .maxHP = 18,
        .attackPower = 4,
        .maxEnergy = 9,
        .speed = 4,
        .requiredXP = 50,
        .rewardXP = 50,
    },
    RankData{ //Destroyer
        .maxHP = 21,
        .attackPower = 4,
        .maxEnergy = 10,
        .speed = 5,
        .requiredXP = 75,
        .rewardXP = 75
    },
    RankData{ //Warlord
        .maxHP = 24,
        .attackPower = 5,
        .maxEnergy = 12,
        .speed = 5,
        .requiredXP = 100,
        .rewardXP = 100
    },
    RankData{ // Titan
        .maxHP = 27,
        .attackPower = 5,
        .maxEnergy = 14,
        .speed = 6,
        .requiredXP = 150,
        .rewardXP = 150
    },
    RankData{ // Overlord
        .maxHP = 30,
        .attackPower = 6,
        .maxEnergy = 15,
        .speed = 6,
        .requiredXP = 999999,
        .rewardXP = 150
    }
};