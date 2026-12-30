#include <iostream>
#include "Point.hpp"
#include "PointCloud.h"
#include <stdexcept>

int main() {
    PointCloud cloud1;
    try {
        cloud1.loadFromFile("data/cube.xyz");
        cloud1.loadFromFile("data/Invalid.xyz");
    } catch (const std::runtime_error& e) {
        std::cerr << "ERROR:" << e.what() << std::endl;
    }
    std::cout << cloud1.size() << std::endl;
    return 0;
}