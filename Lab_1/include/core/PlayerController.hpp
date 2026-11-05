#pragma once
#include "Controller.hpp"
#include "InputHandler.hpp"
#include "Cursor.hpp"
#include <memory>

enum class Mode {
    Normal,
    Targetting
};

class PlayerController : public Controller {
private:
    InputHandler inputHandler;
    Mode currentMode;
    std::unique_ptr<Cursor> cursor;
    Abilities usingAbility;

public:
    PlayerController();
    Command getCommand(const Robot& self, const Field& field);
    Command readMenuInput() const;

    bool isTargetting() const;
    Point getCursorPosition() const;
    int getCursorRadius() const;
};