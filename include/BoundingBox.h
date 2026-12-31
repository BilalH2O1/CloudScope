//
// Created by Bilal Abdulwahab on 2026-12-30.
//
#ifndef BOUNDINGBOX_H
#define BOUNDINGBOX_H
#include "Point.hpp"

struct BoundingBox{
    Point min;
    Point max;

    Point getCenter() const {
        return {(min.x + max.x)* 0.5f,
            (min.y + max.y) *0.5f ,
            (min.z + max.z)* 0.5f};
    }

    Point getSize() const {
        return {max.x - min.x, //width
            max.y - min.y, //height
            max.z - min.z //depth
        };
    }


};
#endif //BOUNDINGBOX_H
