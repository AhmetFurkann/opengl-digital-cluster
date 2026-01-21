#ifndef UTILS_H
#define UTILS_H

#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <filesystem>
#include <algorithm>
#include <iostream>

namespace fs = std::filesystem;

struct Point
{
  float x;
  float y;
  float z {0.0f};
};

struct Color{
    uint_fast8_t red;
    uint_fast8_t green;
    uint_fast8_t blue;
    uint_fast8_t opacity;
};

float normalize_value(float value, float r_min, float r_max, float t_min, float t_max);
float degreeToRad(float angle);
Point polartToCartesien(float centerX, float centerY, float radius, float angle);
glm::vec2 polarCartesien(const glm::vec2 &point, float angleRadians, float radius);
//void vector1DToArray(std::vector<float> vector, float array);
fs::path getProjectRoot();

#endif