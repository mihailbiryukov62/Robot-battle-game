#pragma once

enum class KeyAction {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,

    Wait,

    AbilityAOE,
    AbilityLongHit,
    AbilityHeal,
    AbilityTeleportation,

    ItemHealth,
    ItemEnergy,
    ItemAttackBoost,

    ConfirmTarget,
    CycleRenderMode,

    Save,
    Load,
    Exit
};