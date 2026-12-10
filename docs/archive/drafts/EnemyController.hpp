#pragma once
#include "Controllers/Controller.hpp"
#include "core/Point.hpp"
#include "Robots/Robot.hpp"
#include "Field/Field.hpp"

class EnemyController : public Controller {
public:
    EnemyController();
    Command getCommand(const Robot& self, const Field& field);
};