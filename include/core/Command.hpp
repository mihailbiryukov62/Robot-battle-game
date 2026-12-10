#pragma once
#include "Abilities/AbilityTarget.hpp"
#include "Items/Item.hpp"
#include "core/Point.hpp"

enum class Action {
    Move,
    Wait,
    UseAbility,
    CursorMove,
    ComfirmTarget,
    CycleRenderMode,
    UseItem,
    Save,
    Load,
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
    Action type = Action::None;
    Direction direction = Direction::Stop;
    Abilities ability = Abilities::None;
    Point target = Point{-1, -1};
    ItemType item = ItemType::None;
};