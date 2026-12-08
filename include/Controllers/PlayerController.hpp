#pragma once
#include "Controller.hpp"
#include "core/Cursor.hpp"
#include <memory>

class InputHandler;

enum class Mode {
    Normal,
    Targetting
};

class PlayerController : public Controller {
private:
    InputHandler& input;

    Mode currentMode;
    std::unique_ptr<Cursor> cursor;
    Abilities usingAbility;

    void resetTargeting();

public:
    PlayerController(InputHandler& input);
    Command getCommand(const Robot& self, const Field& field) override;

    bool isTargetting() const;
    Point getCursorPosition() const;
    int getCursorRadius() const;
};