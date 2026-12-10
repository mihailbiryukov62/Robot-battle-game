#pragma once
#include "Controllers/Controller.hpp"

class RandomController : public Controller {
public:
    Command getCommand(const Robot& self, const Field& field) override;
};