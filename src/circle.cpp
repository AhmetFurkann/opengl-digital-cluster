#include "circle.h"
#include "cluster_bar_utils.h"

Circle::Circle(float radius, bool isFilled){
    // The radius unit is pixel!
    this->radius = radius;
    this->isFilled = isFilled;
    this->color = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    this->location = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
};

Circle::Circle(){
    this->color = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    this->location = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
};

void Circle::setRadius(float radius){
    this->radius = radius;
};

void Circle::setFilled(bool isFilled){
    this->isFilled = isFilled;
}

void Circle::setColor(Color color){
    this->color = glm::vec4(color.red, color.green, color.blue, color.opacity);
};

void Circle::setLocation(Point location){
    this->location = glm::vec4(location.x, location.y, location.z, 1.0f);
};

float Circle::getRadius(){
    return this->radius;
};

bool Circle::getFilled(){
    return this->isFilled;
};

glm::vec4 Circle::getColor(){
    return this->color;
};

glm::vec4 Circle::getLocation(){
    return this-> location;
};

void Circle::createCircle(std::vector<float> &circlePoints, float thickness){
    for (size_t i = 0; i <= 360; i++){

        // The first parameter is centerX of the circle
        // The second parmater is centerY of the circle
        // The third parameter is radius of the circle
        // The fourth parameter is angle of the circle
        
        Point nearFirstPoint = polartToCartesien(0.0f, 0.0f, this->radius, i);
        Point farFirstPoint = polartToCartesien(0.0f, 0.0f, this->radius + thickness, i);

        Point nearSecondPoint = polartToCartesien(0.0f, 0.0f, this->radius, i+1);
        Point farSecondPoint = polartToCartesien(0.0f, 0.0f, this->radius + thickness, i+1);
        //std::cout << "PointX: " << firstPoint.x << "PointY: " << firstPoint.y << std::endl;
        createLineWithQuads(nearFirstPoint, farFirstPoint,
                            nearSecondPoint, farSecondPoint, i, thickness, circlePoints);
    }
};

void Circle::createArc(size_t startAngle, size_t arcAngle, std::vector<float> &circlePoints, int direction, float thickness){
    size_t steps = 0;
    size_t currentAngle = 0;
    //thickness = 75.0f;
    if(arcAngle > startAngle){
        //direction = 1;
        steps = arcAngle - startAngle;
    } else {
        steps = (arcAngle + 360 - startAngle) % 360;
        //direction = -1;
    }

    for (size_t i = 0; i < steps; i++){
        currentAngle = (startAngle + i*direction) % 360;
        Point nearFirstPoint = polartToCartesien(0.0f, 0.0f, this->radius, currentAngle);
        Point farFirstPoint = polartToCartesien(0.0f, 0.0f, this->radius + thickness, currentAngle);

        Point nearSecondPoint = polartToCartesien(0.0f, 0.0f, this->radius, currentAngle+direction);
        Point farSecondPoint = polartToCartesien(0.0f, 0.0f, this->radius + thickness, currentAngle+direction);
        //std::cout << "PointX: " << firstPoint.x << "PointY: " << firstPoint.y << std::endl;
        createLineWithQuads(nearFirstPoint, farFirstPoint,
                            nearSecondPoint, farSecondPoint, currentAngle, thickness, circlePoints);
	}
}
