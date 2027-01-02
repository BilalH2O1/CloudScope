//
// Created by Bilal Abdulwahab on 2026-12-29.
//

#ifndef POINTCLOUD_H
#define POINTCLOUD_H
#include "Point.hpp"
#include "BoundingBox.h"
#include <vector>

class PointCloud {
public:
    void addPoint(const Point& point);
    std::size_t size() const;
    void clear();
    void loadFromFile(const std::string& filename);
    BoundingBox getBoundingBox() const;
    const std::vector<Point>& getPoints() const;
private:
    std::vector<Point> points;
};
#endif //POINTCLOUD_H
