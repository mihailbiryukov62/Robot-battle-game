#pragma once
#include "Controller.hpp"
#include "core/Cursor.hpp"
#include <memory>

enum class Mode {
    Normal,
    Targetting
};

class PlayerController : public Controller {
private:
    Mode currentMode;
    std::unique_ptr<Cursor> cursor;
    Abilities usingAbility;

public:
    PlayerController();
    Command getCommand(const Robot& self, const Field& field, InputHandler& input);

    bool isTargetting() const;
    Point getCursorPosition() const;
    int getCursorRadius() const;
};