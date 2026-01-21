#ifndef CIRCLE_H
#define CIRCLE_H

#include "utils.h"
// <iostream> and <glm.hpp> imported from "utils.h"
#include <vector>

class Circle{
    private:
        float radius;
        bool isFilled;
        glm::vec4 location;
        glm::vec4 color;

    public:
        Circle(float radius, bool isFilled);
        Circle();
        void setRadius(float radius);
        void setFilled(bool isFilled);
        void setColor(Color color);
        void setLocation(Point location);
        //createCircle will create a 360 degree Circle
        //A createArc method should be added!!
        void createCircle(std::vector<float> &circlePoints, float thickness = 3.5f);
        void createArc(size_t startAngle, size_t arcAngle, std::vector<float> &circlePoints, int direction=1, float thickness = 50.0f);
        // void createArc(size_t startAngle, size_t arcAngle, std::vector<float> &circlePoints, float thickness = 50.0f);

        float getRadius();
        bool getFilled();
        glm::vec4 getColor();
        glm::vec4 getLocation();
};
#endif