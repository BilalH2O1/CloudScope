#include <iostream>
#include "Point.hpp"
#include "PointCloud.h"

int main() {
    Point pointTest1(1.0f,2.0f,3.0f);
    Point pointTest2(1.0f,2.0f,3.0f);
    Point pointTest3(1.0f,2.0f,3.0f);
    /*std::cout << "Coordinates: " << point.x << ", " << point.y << ", " << point.z << std::endl;
    std::cout << sizeof(Point);
    */
    PointCloud point_cloud;
    std::cout << "Initial size: " << point_cloud.size() << std::endl;
    point_cloud.addPoint(pointTest1);
    point_cloud.addPoint(pointTest2);
    point_cloud.addPoint(pointTest3);
    std::cout << "New size: " << point_cloud.size() << std::endl;
    point_cloud.clear();
    std::cout << "New size after clearing: " << point_cloud.size() << std::endl;
    return 0;
}