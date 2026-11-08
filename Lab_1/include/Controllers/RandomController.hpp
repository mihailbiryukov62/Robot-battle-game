#pragma once
#include "Controller.hpp"

class RandomController : public Controller {
public:
    RandomController();
    Command getCommand(const Robot& self, const Field& field, InputHandler& input);
};