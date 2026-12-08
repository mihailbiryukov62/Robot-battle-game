#pragma once
#include "Controller.hpp"
#include "Point.hpp"
#include "Robot.hpp"
#include "Field.hpp"

class TeammateController : public Controller {
public:
    TeammateController();
    Command getCommand(const Robot& self, const Field& field);
};