#pragma once
#include <string_view>

enum class Abilities {
    AOE_Hit,
    LongHit,
    Heal,
    Teleportation,
    None
};

inline std::string_view to_string(Abilities ability) {
    switch (ability)
    {
    case Abilities::AOE_Hit:       return "AOE_Hit";
    case Abilities::LongHit:       return "LongHit";
    case Abilities::Heal:          return "Heal";
    case Abilities::Teleportation: return "Teleportation";
    default:                       return "Unknown";
    }
}