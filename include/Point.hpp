//
// Created by Bilal Abdulwahab on 2026-12-29.
//

#ifndef POINT_HPP
#define POINT_HPP
#include <ostream>

struct Point {
    float x;
    float y;
    float z;

    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ", " << p.z << ")";
        return os;
    }
};
#endif //POINT_HPP
