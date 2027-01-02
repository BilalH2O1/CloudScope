cmake_minimum_required(VERSION 3.30)
project(CloudScope)

set(CMAKE_CXX_STANDARD 20)

add_executable(CloudScope src/main.cpp
        include/Point.hpp
        include/PointCloud.h
        src/PointCloud.cpp
        include/BoundingBox.h)

target_include_directories(CloudScope PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(glfw3 REQUIRED)
target_link_libraries(CloudScope PRIVATE glfw)

find_package(OpenGL REQUIRED)
target_link_libraries(CloudScope PRIVATE OpenGL::GL)