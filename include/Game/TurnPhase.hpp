#pragma once

enum class TurnPhase {
    RoundStart,
    AbilitySelection,
    PlayerTurnStart,
    PlayerAction,
    PlayerTurnEnd,
    ComputerTurn,
    RoundEnd,
    Finished
};