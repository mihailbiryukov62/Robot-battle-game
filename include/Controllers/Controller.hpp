#pragma once
#include "core/Command.hpp"

class Robot;
class Field;

class Controller {
public:
    virtual Command getCommand(const Robot& self, const Field& field) = 0;
    virtual ~Controller() = default;
};