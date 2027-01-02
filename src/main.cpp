#include <iostream>
//#include "Point.hpp"
//#include "PointCloud.h"
//#include "BoundingBox.h"
//#include <stdexcept>
#include <fstream>
#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
//#include "BoundingBox.h"
#include <sstream>
#include "PointCloud.h"


std::string readShaderFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file :" + filename);
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}
bool checkShaderCompilation(GLuint shader) {
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar info[1024];
        glGetShaderInfoLog(shader,1024, nullptr, info);
        std::cerr << "Compilation error : " << info <<  std::endl;
    }
    return success;
}

bool checkProgramLinking(GLuint program) {
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLchar info[1024];
        glGetProgramInfoLog(program, 1024, nullptr, info);
        std::cerr << "Could not link program : " << info << std::endl;
    }
    return success;
}
int main() {
    /*PointCloud cloud1;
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
    BoundingBox bounding_box({-4,-1,-5}, {5,7,8});
    Point center = bounding_box.getCenter();

    std::cout << center.x << ", "
              << center.y << ", "
              << center.z << std::endl;

    Point size = bounding_box.getSize();

    std::cout << size.x << ", "
              << size.y << ", "
              << size.z << std::endl;
              */

    PointCloud cloud;
    cloud.loadFromFile("data/cube.xyz");
    const auto& points = cloud.getPoints();

    if (glfwInit() == GLFW_FALSE) {
        std::cerr << "Error occured" << std::endl;
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(
    1280,
    720,
    "CloudScope",
    nullptr,
    nullptr
);
    if (window == nullptr) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glClearColor(0.15f, 0.0f, 0.35f, 1.0f);

    //creating shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    if (vertexShader == 0 || fragmentShader ==0) {
        std::cerr << "ERROR while creating shader" << std::endl;
        glDeleteShader(fragmentShader);
        glDeleteShader(vertexShader);
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    //creating the source
    std::string vertexSource = readShaderFile("shaders/point.vert");
    const char* sourceVertPtr = vertexSource.c_str();
    glShaderSource(vertexShader, 1, &sourceVertPtr ,nullptr);

    std::string fragmentSource = readShaderFile("shaders/point.frag");
    const char* sourceFragPtr = fragmentSource.c_str();
    glShaderSource(fragmentShader, 1, &sourceFragPtr, nullptr);

    //compiling
    glCompileShader(vertexShader);
    glCompileShader(fragmentShader);

    //checking compilation
    bool vertexCompiled = checkShaderCompilation(vertexShader);
    bool fragmentCompiled = checkShaderCompilation(fragmentShader);

    if (!vertexCompiled || !fragmentCompiled) {
        glDeleteShader(fragmentShader);
        glDeleteShader(vertexShader);
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    if (!checkProgramLinking(program)) {
        glDeleteShader(fragmentShader);
        glDeleteShader(vertexShader);
        glDeleteProgram(program);
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glUseProgram(program);

    GLint angleLocation = glGetUniformLocation(program, "angle");

    GLuint VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glPointSize(20.0f);

    GLuint VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
    GL_ARRAY_BUFFER,
    points.size() * sizeof(Point),
    points.data(),
    GL_STATIC_DRAW
);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Point), nullptr);
    glEnableVertexAttribArray(0);


    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        float angle = static_cast<float>(glfwGetTime() * 30.0);
        glUniform1f(angleLocation, angle);
        glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(points.size()));
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
