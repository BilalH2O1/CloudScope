cmake_minimum_required(VERSION 3.30)
project(CloudScope)

set(CMAKE_CXX_STANDARD 20)

add_executable(CloudScope src/main.cpp)

target_include_directories(CloudScope PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)