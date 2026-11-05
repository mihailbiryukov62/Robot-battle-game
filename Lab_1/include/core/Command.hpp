#pragma once
#include "AbilityTarget.hpp"
#include "Point.hpp"

enum class Action {
    Move,
    Attack,
    Wait,
    UseAbility,
    CursorMove,
    ComfirmTarget,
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
    Point target = Point{-1, -1};
};