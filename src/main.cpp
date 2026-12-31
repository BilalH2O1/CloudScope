#include <iostream>
#include "Point.hpp"
#include "PointCloud.h"
#include "BoundingBox.h"
#include <stdexcept>

#include "BoundingBox.h"

int main() {
    PointCloud cloud1;
    try {
        cloud1.loadFromFile("data/asymmetric.xyz");
    } catch (const std::runtime_error& e) {
        std::cerr << "ERROR:" << e.what() << std::endl;
    }
    BoundingBox box = cloud1.getBoundingBox();

    std::cout << "Min: " << box.min << '\n';
    std::cout << "Max: " << box.max << '\n';
    std::cout << "Center: " << box.getCenter() << '\n';
    std::cout << "Size: " << box.getSize() << '\n';
    /*BoundingBox bounding_box({-4,-1,-5}, {5,7,8});
    Point center = bounding_box.getCenter();

    std::cout << center.x << ", "
              << center.y << ", "
              << center.z << std::endl;

    Point size = bounding_box.getSize();

    std::cout << size.x << ", "
              << size.y << ", "
              << size.z << std::endl;
              */

    return 0;
}
