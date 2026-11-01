#pragma once
#include "Controller.hpp"
#include "Point.hpp"
#include "Robot.hpp"
#include "Field.hpp"

class RandomController : public Controller {
public:
    RandomController();
    Command getCommand(const Robot& self, const Field& field);
};