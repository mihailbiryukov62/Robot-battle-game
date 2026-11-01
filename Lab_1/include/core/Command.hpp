#pragma once

enum class Action {
    Move,
    Attack,
    Wait,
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
};