#pragma once

#include "Field/FieldState.hpp"
#include "Game/TurnPhase.hpp"

#include <string>

struct GameLoopState {
    FieldState field;
    TurnPhase phase;
    std::string lastMessage;
    bool playerAbilityUsed = false;
};