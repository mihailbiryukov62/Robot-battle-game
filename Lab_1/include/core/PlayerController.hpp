#pragma once
#include "Controller.hpp"
#include "InputHandler.hpp"

class PlayerController : public Controller {
private:
    InputHandler inputHandler;

public:
    PlayerController();
    Command getCommand(const Robot& self, const Field& field);
};