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

