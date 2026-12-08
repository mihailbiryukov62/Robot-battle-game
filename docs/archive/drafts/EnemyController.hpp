#pragma once
#include "Controller.hpp"
#include "Point.hpp"
#include "Robot.hpp"
#include "Field.hpp"

class EnemyController : public Controller {
public:
    EnemyController();
    Command getCommand(const Robot& self, const Field& field);
};