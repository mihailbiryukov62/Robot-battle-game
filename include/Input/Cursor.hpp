#pragma once
#include "core/Point.hpp"
#include "core/Command.hpp"

class Field;

class Cursor {
private:
    Point position;
    int radius;
    Point center;
    Abilities usingAbility;

public:
    Cursor(const Point& center, int radius, Abilities ability);
    void move(Direction dir, const Field& field);
    Point getPosition() const;
    int getRadius() const;
    bool isValidTarget(const Field& field) const; //возможно будет рудиментом
};