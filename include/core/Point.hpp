#pragma once

struct Point {
    int x;
    int y;

    bool operator==(const Point& otherPoint) const {
        return x == otherPoint.x && y == otherPoint.y;
    }

    bool operator!=(const Point& otherPoint) const {
        return !(*this == otherPoint);
    }
};