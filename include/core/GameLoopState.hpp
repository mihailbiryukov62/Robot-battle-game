#pragma once

#include "FieldState.hpp"
#include "TurnPhase.hpp"

#include <string>

struct GameLoopState {
    FieldState field;
    TurnPhase phase;
    std::string lastMessage;
    bool playerAbilityUsed = false;
};