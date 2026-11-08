#pragma once
#include "core/Command.hpp"

class Robot;
class Field;
class InputHandler;

class Controller {
public:
    virtual Command getCommand(const Robot& self, const Field& field, InputHandler& input) = 0;
    virtual ~Controller() = default;
};