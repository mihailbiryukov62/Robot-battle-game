#pragma once
#include "AbilityTarget.hpp"

enum class Action {
    Move,
    Attack,
    Wait,
    UseAbility,
    Exit
};

enum class Direction {
    Up,
    Down,
    Right,
    Left,
    Stop
};

struct Command {
    Action type;
    Direction direction;
    Abilities ability = Abilities::None;
};