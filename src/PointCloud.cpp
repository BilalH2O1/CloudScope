//
// Created by Bilal Abdulwahab on 2026-12-29.
//
#include "PointCloud.h"
#include <fstream>
#include <sstream>
#include <iostream>

void PointCloud::addPoint(const Point &point) {
    points.push_back(point);
}

std::size_t PointCloud::size() const {
    return points.size();
}

void PointCloud::clear() {
    points.clear();
}

void PointCloud::loadFromFile(const std::string &filename) {
    PointCloud tempCloud;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file :" + filename);
    }
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        float x;
        float y;
        float z;
        if (iss >> x >> y >> z) {
            Point pointRead(x,y,z);
            tempCloud.addPoint(pointRead);
            /*or I could have done tempPoint.addPoint(Point{x,y,z})*/
        } else {
            throw std::runtime_error("Invalid point data: " + line);
        }
    }
    if (file.bad()) {
        throw std::runtime_error("Fatal reading file: " + filename);
    }
    if (tempCloud.size() == 0) {
        throw std::runtime_error("File is empty : " + filename);
    }
    points.swap(tempCloud.points);
}

BoundingBox PointCloud::getBoundingBox() const {
    if (size() == 0) {
        throw std::runtime_error("Cannot compute bounding box of an empty point cloud");
    }
    BoundingBox bounding_box{points.front(), points.front()};

    for (size_t i = 1; i < points.size(); i++) {
        float minX = std::min(bounding_box.min.x, points[i].x);
        float minY = std::min(bounding_box.min.y, points[i].y);
        float minZ = std::min(bounding_box.min.z, points[i].z);

        float maxX = std::max(bounding_box.max.x, points[i].x);
        float maxY = std::max(bounding_box.max.y, points[i].y);
        float maxZ = std::max(bounding_box.max.z, points[i].z);

        bounding_box.min = {minX, minY, minZ};
        bounding_box.max = {maxX, maxY, maxZ};
    }
    return bounding_box;
}

const std::vector<Point>& PointCloud::getPoints() const {
    return points;
}


