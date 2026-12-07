#pragma once
#include "AbilityTarget.hpp"
#include "Items/Item.hpp"
#include "Point.hpp"

enum class Action {
    Move,
    Wait,
    UseAbility,
    CursorMove,
    ComfirmTarget,
    CycleRenderMode,
    UseItem,
    Exit,
    None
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
    ItemType item = ItemType::None;
};