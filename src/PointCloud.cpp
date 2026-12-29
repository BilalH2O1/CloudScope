//
// Created by Bilal Abdulwahab on 2026-12-29.
//
#include "PointCloud.h"

void PointCloud::addPoint(const Point &point) {
    points.push_back(point);
}

std::size_t PointCloud::size() const {
    return points.size();
}

void PointCloud::clear() {
    points.clear();
}

