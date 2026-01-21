#include "cluster_bar_utils.h"
// Need <iostream> but imported from "utils.h"

// This method is written because of needing to use multiple times for both in
// while calculating baseBars in cluster and also calculating rmp numbers.
std::vector<Point> findCircularCoords(float centerX, float centerY, float radius, int count, float startAngle, float finishAngle){
    std::vector<Point> coords;
    Point singlePoint;
    float angle = finishAngle;
    float angleBetweenBars = (finishAngle - startAngle) / count;
    for (size_t i = 0; i <= count; i++) {
        singlePoint = polartToCartesien(centerX, centerY, radius, angle);
        angle = angle - angleBetweenBars;
        coords.push_back(singlePoint);
    }
    return coords;
};

std::vector<float> findMainBarVerts(float start_angle, float finish_angle, int total_rpm, float radius, float bar_length, float thickness){
  float angleBetweenBars = (finish_angle - start_angle) / total_rpm;

  std::vector<Point> lineStartPoint, lineStopPoint;
  Point lineStartUpPoint, lineStartDownPoint;
  Point lineStopUpPoint, lineStopDownPoint;

  lineStartPoint = findCircularCoords(0.0f, 0.0f, radius, total_rpm, start_angle, finish_angle);
  lineStopPoint = findCircularCoords(0.0f, 0.0f, radius + bar_length,  total_rpm, start_angle, finish_angle);

  float angle = finish_angle;
  std::vector<float> mainBars;
  float barThickness = thickness;
  int counter = 0;
  for (size_t i = 0; i <= total_rpm; i++) {

    lineStartUpPoint = polartToCartesien(lineStartPoint[i].x, lineStartPoint[i].y, barThickness, angle-90);
    lineStartDownPoint = polartToCartesien(lineStartPoint[i].x, lineStartPoint[i].y, barThickness, angle+90);

    lineStopUpPoint = polartToCartesien(lineStopPoint[i].x, lineStopPoint[i].y, barThickness, angle-90);
    lineStopDownPoint = polartToCartesien(lineStopPoint[i].x, lineStopPoint[i].y, barThickness, angle+90);

    angle = angle - angleBetweenBars;

    mainBars.push_back(lineStartUpPoint.x);
    mainBars.push_back(lineStartUpPoint.y);
    mainBars.push_back(lineStartUpPoint.z);
    mainBars.push_back(1.0f);
    mainBars.push_back(1.0f);

    mainBars.push_back(lineStartDownPoint.x);
    mainBars.push_back(lineStartDownPoint.y);
    mainBars.push_back(lineStartDownPoint.z);
    mainBars.push_back(1.0f);
    mainBars.push_back(0.0f);

    mainBars.push_back(lineStopDownPoint.x);
    mainBars.push_back(lineStopDownPoint.y);
    mainBars.push_back(lineStopDownPoint.z);
    mainBars.push_back(0.0f);
    mainBars.push_back(0.0f);

    mainBars.push_back(lineStartUpPoint.x);
    mainBars.push_back(lineStartUpPoint.y);
    mainBars.push_back(lineStartUpPoint.z);
    mainBars.push_back(1.0f);
    mainBars.push_back(1.0f);

    mainBars.push_back(lineStopDownPoint.x);
    mainBars.push_back(lineStopDownPoint.y);
    mainBars.push_back(lineStopDownPoint.z);
    mainBars.push_back(0.0f);
    mainBars.push_back(0.0f);

    mainBars.push_back(lineStopUpPoint.x);
    mainBars.push_back(lineStopUpPoint.y);
    mainBars.push_back(lineStopUpPoint.z);
    mainBars.push_back(0.0f);
    mainBars.push_back(1.0f);

    // mainBars.push_back(lineStartPoint.x);
    // mainBars.push_back(lineStartPoint.y);
    // mainBars.push_back(lineStartPoint.z);
    //
    // mainBars.push_back(lineStopPoint.x);
    // mainBars.push_back(lineStopPoint.y);
    // mainBars.push_back(lineStopPoint.z);

  }
  return mainBars;
}

std::vector<float> findMiddleBarsVerts(float start_angle, float finish_angle, int total_rpm, float radius, float bar_length, float thickness, int range){
  float angleBetweenBars = (finish_angle - start_angle) / total_rpm;
  // std::cout << "The Angle Between " << angleBetweenBars << std::endl;

  Point lineStartPoint, lineStopPoint;

  Point lineStartUpPoint, lineStartDownPoint;
  Point lineStopUpPoint, lineStopDownPoint;

  float angle = finish_angle;
  std::vector<float> middleBars;
  float barThickness = thickness;
  for (size_t i = 0; i <= total_rpm; i++) {

    if(i%range != 0){
    // std::cout << "The Angle: " << angle << std::endl;
      lineStartPoint = polartToCartesien(0.0f, 0.0f, radius, angle);
      lineStopPoint = polartToCartesien(0.0f, 0.0f, radius + bar_length, angle);

      // std::cout << "The Start Point X: " << lineStartPoint.x << std::endl;
      // std::cout << "The Start Point Y: " << lineStartPoint.y << std::endl;

      lineStartUpPoint = polartToCartesien(lineStartPoint.x, lineStartPoint.y, barThickness, angle-90);
      lineStartDownPoint = polartToCartesien(lineStartPoint.x, lineStartPoint.y, barThickness, angle+90);

      lineStopUpPoint = polartToCartesien(lineStopPoint.x, lineStopPoint.y, barThickness, angle-90);
      lineStopDownPoint = polartToCartesien(lineStopPoint.x, lineStopPoint.y, barThickness, angle+90);

      middleBars.push_back(lineStartUpPoint.x);
      middleBars.push_back(lineStartUpPoint.y);
      middleBars.push_back(lineStartUpPoint.z);
      middleBars.push_back(1.0f);
      middleBars.push_back(1.0f);

      middleBars.push_back(lineStartDownPoint.x);
      middleBars.push_back(lineStartDownPoint.y);
      middleBars.push_back(lineStartDownPoint.z);
      middleBars.push_back(1.0f);
      middleBars.push_back(0.0f);

      middleBars.push_back(lineStopDownPoint.x);
      middleBars.push_back(lineStopDownPoint.y);
      middleBars.push_back(lineStopDownPoint.z);
      middleBars.push_back(0.0f);
      middleBars.push_back(0.0f);

      middleBars.push_back(lineStartUpPoint.x);
      middleBars.push_back(lineStartUpPoint.y);
      middleBars.push_back(lineStartUpPoint.z);
      middleBars.push_back(1.0f);
      middleBars.push_back(1.0f);

      middleBars.push_back(lineStopDownPoint.x);
      middleBars.push_back(lineStopDownPoint.y);
      middleBars.push_back(lineStopDownPoint.z);
      middleBars.push_back(0.0f);
      middleBars.push_back(0.0f);

      middleBars.push_back(lineStopUpPoint.x);
      middleBars.push_back(lineStopUpPoint.y);
      middleBars.push_back(lineStopUpPoint.z);
      middleBars.push_back(0.0f);
      middleBars.push_back(1.0f);
    }
    angle = angle - angleBetweenBars;
  }
  return middleBars;
}

float findSlope(Point firstPoint, Point secondPoint){
  return (secondPoint.y - firstPoint.y) / (secondPoint.x - firstPoint.x);
}

float slopeToAngle(float slope){
  return atan(slope);
}

void create4PointLine(Point firstPoint, Point secondPoint, float degree, float thickness, std::vector<float> &linePointsContainer){

  Point firstPointUp, firstPointDown, secondPointUp, secondPointDown;
  //float slope = findSlope(firstPoint, secondPoint);
  //float degree = slopeToAngle(slope);

  firstPointUp = polartToCartesien(firstPoint.x, firstPoint.y, thickness, degree);
  firstPointDown = polartToCartesien(firstPoint.x, firstPoint.y, thickness, 180 + degree);
  // firstPointUp.y -= 0.01;
  // std::cout << "First Point X: " << firstPoint.x << std::endl;
  // std::cout << "Firts Point Y: " << firstPoint.y << std::endl;

  secondPointUp = polartToCartesien(secondPoint.x, secondPoint.y,thickness, degree+1);
  secondPointDown = polartToCartesien(secondPoint.x, secondPoint.y, thickness, 180 + degree+1);

  linePointsContainer.push_back(firstPointDown.x);
  linePointsContainer.push_back(firstPointDown.y);
  linePointsContainer.push_back(firstPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(firstPointUp.x);
  linePointsContainer.push_back(firstPointUp.y);
  linePointsContainer.push_back(firstPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(secondPointDown.x);
  linePointsContainer.push_back(secondPointDown.y);
  linePointsContainer.push_back(secondPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);

  linePointsContainer.push_back(firstPointUp.x);
  linePointsContainer.push_back(firstPointUp.y);
  linePointsContainer.push_back(firstPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(secondPointDown.x);
  linePointsContainer.push_back(secondPointDown.y);
  linePointsContainer.push_back(secondPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);

  linePointsContainer.push_back(secondPointUp.x);
  linePointsContainer.push_back(secondPointUp.y);
  linePointsContainer.push_back(secondPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(1.0f);
};

void createLineWithQuads(Point firstPoint, Point secondPoint, float degree, float thickness, std::vector<float> &linePointsContainer){

  Point firstPointUp, firstPointDown, secondPointUp, secondPointDown;

  firstPointUp = polartToCartesien(firstPoint.x, firstPoint.y, thickness, degree);
  firstPointDown = polartToCartesien(firstPoint.x, firstPoint.y, thickness, 180 + degree);

  secondPointUp = polartToCartesien(secondPoint.x, secondPoint.y, thickness, degree);
  secondPointDown = polartToCartesien(secondPoint.x, secondPoint.y, thickness, 180 + degree);

  linePointsContainer.push_back(firstPointDown.x);
  linePointsContainer.push_back(firstPointDown.y);
  linePointsContainer.push_back(firstPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(firstPointUp.x);
  linePointsContainer.push_back(firstPointUp.y);
  linePointsContainer.push_back(firstPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(secondPointDown.x);
  linePointsContainer.push_back(secondPointDown.y);
  linePointsContainer.push_back(secondPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);

  linePointsContainer.push_back(firstPointUp.x);
  linePointsContainer.push_back(firstPointUp.y);
  linePointsContainer.push_back(firstPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(secondPointDown.x);
  linePointsContainer.push_back(secondPointDown.y);
  linePointsContainer.push_back(secondPointDown.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);

  linePointsContainer.push_back(secondPointUp.x);
  linePointsContainer.push_back(secondPointUp.y);
  linePointsContainer.push_back(secondPointUp.z);
  // These 2 coordinates for texture coordinates.
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(1.0f);

}

void createLineWithQuads(const glm::vec3 &start,
                         const glm::vec3 &end,
                         //const glm::vec3 &color,
                         float thickness,
                         std::vector<float> &linePointsContainer)
{
  /*

               TL*    end   *TR
                  |‾‾‾ | ‾‾‾|
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |  
                  |    |    |
                  |___ | ___|
               BL*   start    *BR



               /‾‾‾‾‾/‾‾‾‾‾/
              /     /     /
             /     /     / 
            /     /     /
           /     /     /

  start: glm::vec3 &start;
  end  : glm::vec3 &end;
  TL   : Top-Left
  TR   : Top-Right
  BL   : Bottom-Left
  BR   : Bottom-Right

  TR.x = start.x * cos(90)
  */

  thickness /= 2;
  glm::vec2 delta = end - start;
  glm::vec2 lineDir = glm::normalize(delta);

  // Angle in radians relative to +X axis
  float angleRad = std::atan2(lineDir.y, lineDir.x);

  // Convert to degrees if needed:
  float angleDeg = glm::degrees(angleRad);

  float bottomRightDegree = angleDeg + 90.0f;
  float bottomLeftDegree = angleDeg - 90.0f;

  float bottomRightRadian = degreeToRad(bottomRightDegree);
  float bottomLeftRadian = degreeToRad(bottomLeftDegree);

  glm::vec3 bottomRight {polarCartesien(start, bottomRightRadian, thickness), 0.0f};
  glm::vec3 bottomLeft {polarCartesien(start, bottomLeftRadian, thickness), 0.0f};

  float topRightDegree = angleDeg + 90.0f;
  float topLeftDegree = angleDeg - 90.0f;

  float topRightRadian = degreeToRad(topRightDegree);
  float topLeftRadian = degreeToRad(topLeftDegree);

  glm::vec3 topRight {polarCartesien(end, topRightRadian, thickness), 0.0f};
  glm::vec3 topLeft {polarCartesien(end, topLeftRadian, thickness), 0.0f};

  //std::cout << "DEBUG: " << std::endl;
  //std::cout << "The vec2 start val: " << start.x << " " << start.y << " " << start.z << std::endl;
  //std::cout << "The bottomRight val: " << bottomRight.x << " " << bottomRight.y << " " << bottomRight.z << std::endl;
  //std::cout << "The bottomLeft val: " << bottomLeft.x << " " << bottomLeft.y << " " << bottomLeft.z << std::endl;

  //std::cout << "The topRight val: " << topRight.x << " " << topRight.y << " " << topRight.z << std::endl;
  //std::cout << "The topLeft val: " << topLeft.x << " " << topLeft.y << " " << topLeft.z << std::endl;

  /* TEXTURE COORDS
  Texture coords generally follows [0,1] range.
               0,1           1,1                 
                TL*   end   *TR
                  |‾‾‾ | ‾‾‾|
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |  
                  |    |    |
                  |___ | ___|
               BL*   start   *BR
               0,0           1,0 

  Bottom Right: 1,0
  Bottom Left : 0,0
  Top Right   : 1,1
  Top Left    : 0,1
  */

  // Creating Quad Line with Two Triangle
  // First Triangle
  linePointsContainer.push_back(bottomRight.x);
  linePointsContainer.push_back(bottomRight.y);
  linePointsContainer.push_back(bottomRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);


  linePointsContainer.push_back(topRight.x);
  linePointsContainer.push_back(topRight.y);
  linePointsContainer.push_back(topRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(1.0f);


  linePointsContainer.push_back(topLeft.x);
  linePointsContainer.push_back(topLeft.y);
  linePointsContainer.push_back(topLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);



  // Second Triangle
  linePointsContainer.push_back(bottomRight.x);
  linePointsContainer.push_back(bottomRight.y);
  linePointsContainer.push_back(bottomRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(bottomLeft.x);
  linePointsContainer.push_back(bottomLeft.y);
  linePointsContainer.push_back(bottomLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(topLeft.x);
  linePointsContainer.push_back(topLeft.y);
  linePointsContainer.push_back(topLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);
}

void createLineWithQuads(Point nearFirstPoint,
                         Point farFirstPoint,
                         Point nearSecondPoint,
                         Point farSecondPoint,
                         float degree, float thickness, std::vector<float> &linePointsContainer)
{
  /*

               TL*    end   *TR
                  |‾‾‾ | ‾‾‾|
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |  
                  |    |    |
                  |___ | ___|
               BL*   start    *BR



               /‾‾‾‾‾/‾‾‾‾‾/
              /     /     /
             /     /     / 
            /     /     /
           /     /     /

  start: glm::vec3 &start;
  end  : glm::vec3 &end;
  TL   : Top-Left
  TR   : Top-Right
  BL   : Bottom-Left
  BR   : Bottom-Right


  TR.x = start.x * cos(90)

  */

  glm::vec3 bottomRight {nearFirstPoint.x, nearFirstPoint.y, 0.0f};
  glm::vec3 bottomLeft {nearSecondPoint.x, nearSecondPoint.y, 0.0f};

  glm::vec3 topRight {farFirstPoint.x, farFirstPoint.y, 0.0f};
  glm::vec3 topLeft {farSecondPoint.x, farSecondPoint.y, 0.0f};

  //std::cout << "DEBUG: " << std::endl;
  //std::cout << "The vec2 start val: " << start.x << " " << start.y << " " << start.z << std::endl;
  //std::cout << "The bottomRight val: " << bottomRight.x << " " << bottomRight.y << " " << bottomRight.z << std::endl;
  //std::cout << "The bottomLeft val: " << bottomLeft.x << " " << bottomLeft.y << " " << bottomLeft.z << std::endl;

  //std::cout << "The topRight val: " << topRight.x << " " << topRight.y << " " << topRight.z << std::endl;
  //std::cout << "The topLeft val: " << topLeft.x << " " << topLeft.y << " " << topLeft.z << std::endl;

  /* TEXTURE COORDS
  Texture coords generally follows [0,1] range.
               0,1           1,1                 
                TL*   end   *TR
                  |‾‾‾ | ‾‾‾|
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |
                  |    |    |  
                  |    |    |
                  |___ | ___|
               BL*   start   *BR
               0,0           1,0 

  Bottom Right: 1,0
  Bottom Left : 0,0
  Top Right   : 1,1
  Top Left    : 0,1
  */

  // Creating Quad Line with Two Triangle
  // First Triangle
  linePointsContainer.push_back(bottomRight.x);
  linePointsContainer.push_back(bottomRight.y);
  linePointsContainer.push_back(bottomRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);


  linePointsContainer.push_back(topRight.x);
  linePointsContainer.push_back(topRight.y);
  linePointsContainer.push_back(topRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(1.0f);


  linePointsContainer.push_back(topLeft.x);
  linePointsContainer.push_back(topLeft.y);
  linePointsContainer.push_back(topLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);


  // Second Triangle
  linePointsContainer.push_back(bottomRight.x);
  linePointsContainer.push_back(bottomRight.y);
  linePointsContainer.push_back(bottomRight.z);
  // Texture Coords
  linePointsContainer.push_back(1.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(bottomLeft.x);
  linePointsContainer.push_back(bottomLeft.y);
  linePointsContainer.push_back(bottomLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(0.0f);

  linePointsContainer.push_back(topLeft.x);
  linePointsContainer.push_back(topLeft.y);
  linePointsContainer.push_back(topLeft.z);
  // Texture Coords
  linePointsContainer.push_back(0.0f);
  linePointsContainer.push_back(1.0f);
}

void calcPointerCoords(float centerX, float centerY, float angle, float forwardLength, float backwardLength, float thickness, std::vector<float> &pointerCoordsContainer){
  Point firstPoint, secondPoint;
  firstPoint = polartToCartesien(centerX, centerY, forwardLength, angle);
  secondPoint = polartToCartesien(centerX, centerY, backwardLength, angle +180);
  createLineWithQuads(firstPoint, secondPoint, 0, thickness, pointerCoordsContainer);

}
