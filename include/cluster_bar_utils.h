#ifndef CLUSTER_BAR_UTILS_H
#define CLUSTER_BAR_UTILS_H

#include <vector>
#include "utils.h"

#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

std::vector<Point> findCircularCoords(float centerX, float centerY, float radius, int count, float startAngle, float finishAngle);
std::vector<float> findMainBarVerts(float start_angle, float finish_angle, int total_rpm, float radius, float bar_length, float thickness);
std::vector<float> findMiddleBarsVerts(float start_angle, float finish_angle, int total_rpm, float radius, float bar_length, float thickness, int range);
void create4PointLine(Point firstPoint, Point secondPoint, float degree, float thickness, std::vector<float> &linePointsContainer);
void createLineWithQuads(Point nearFirstPoint,
                         Point farFirstPoint,
                         Point nearSecondPoint,
                         Point farSecondPoint,
                         float degree, float thickness, std::vector<float> &linePointsContainer);
void createLineWithQuads(const glm::vec3 &start, const glm::vec3 &end, float thickness, std::vector<float> &linePointsContainer);
void calcPointerCoords(float centerX, float centerY, float angle, float forwardLength, float backwardLength, float thickness, std::vector<float> &pointerCoordsContainer);

#endif
