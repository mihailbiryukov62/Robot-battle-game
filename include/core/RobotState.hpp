#pragma once

#include "Faction.hpp"
#include "RankConfig.hpp"
#include "Point.hpp"
#include "AbilityState.hpp"
#include "Statuses/StatusState.hpp"
#include "Items/ItemState.hpp"

#include <vector>

struct RobotState {
    Faction faction;
    Rank rank;
    Point position;

    int currentHP;
    int currentEnergy;
    int currentXP;
    int currentSpeed;

    int pendingAbilityChoices;

    std::vector<AbilityState> abilities;
    std::vector<StatusState> statuses;
    std::vector<ItemState> inventory;
};