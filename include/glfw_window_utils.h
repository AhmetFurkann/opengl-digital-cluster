#ifndef GLFW_WINDOW_UTILS_H
#define GLFW_WINDOW_UTILS_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include <GLFW/glfw3.h>

void processInput(GLFWwindow *window);

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

#endif