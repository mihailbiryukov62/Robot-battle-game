#pragma once
#include "Controllers/Controller.hpp"
#include "Input/Cursor.hpp"

#include <memory>

class Robot;
class Field;

enum class Mode {
    Normal,
    Targetting
};

class PlayerController {
private:
    Mode currentMode = Mode::Normal;
    std::unique_ptr<Cursor> cursor;
    Abilities usingAbility = Abilities::None;

    void resetTargeting();

public:
    Command processCommand(const Command& raw, const Robot& self, const Field& field);
    bool isTargetting() const;
    Point getCursorPosition() const;
    int getCursorRadius() const;
};