#pragma once
#include "RandomGenerator.hpp"

struct Command;
class Robot;
class Field;

class Controller {
public:
    virtual Command getCommand(const Robot& self, const Field& field)=0;
    virtual ~Controller() = default;
};