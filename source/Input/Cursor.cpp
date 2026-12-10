#include "Input/Cursor.hpp"
#include "Field/Field.hpp"

Cursor::Cursor(const Point& center, int radius, Abilities ability) : position(center), radius(radius), center(center), usingAbility(ability) {}

void Cursor::move(Direction dir, const Field& field) {
    Point newPos;
    switch (dir)
    {
    case Direction::Up:
        newPos = Point{position.x, position.y - 1};
        break;
    case Direction::Down:
        newPos = Point{position.x, position.y + 1};
        break;
    case Direction::Left:
        newPos = Point{position.x - 1, position.y};
        break;
    case Direction::Right:
        newPos = Point{position.x + 1, position.y};
        break;
    default:
        return;
    }

    if (!field.insideField(newPos)) return;
    if (newPos.x < center.x - radius || newPos.x > center.x + radius ||
        newPos.y < center.y - radius || newPos.y > center.y + radius) return;
    position = newPos;
}

Point Cursor::getPosition() const {
    return position;
}

bool Cursor::isValidTarget(const Field& field) const {
    if (!field.isPassable(position)) return false;
    return true;
}

int Cursor::getRadius() const {
    return radius;
}