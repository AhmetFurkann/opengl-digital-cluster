#ifndef CLUSTER_GL_CALLER_H
#define CLUSTER_GL_CALLER_H

#include "gl_header_wrapper.h"
#include "cluster_bar_utils.h"
#include "circle.h"
#include "text_renderer.h"
#include "component.h"
#include "shader_program.h"

// TO-DO Handle this sizing!!!
//#define WINDOW_WIDTH 1920.0
//#define WINDOW_HEIGTH 1080.0

#define RPM_LIMIT 80
#define RPM_RANGE 10

#define SPEEDOMETER_LIMIT 320
#define SPEEDOMETER_RANGE 30

class ClusterGLCaller{
private:
    float WINDOW_WIDTH;
    float WINDOW_HEIGTH;

    void prepareShaders();

    void prepareRPM();
    void prepareSpeedometer();

    void drawRMPComponent();
    void drawSpeedometerComponent(float rpm);

    void prepareRpmNumbers();
    void prepareSpeedometerNumbers();

    void drawDebugTriangle();
    void prepareDrawDebugQuad();
    void drawDebugQuad();

    void prepareNeedleComponent();

    Circle quadCircleData;
    Component quadCircleComp;

    // Point Debug Drawer
    Component debugPoint;
    void prepareDebugDrawer(std::vector<float> xyCoords);
    void drawDebugPoint();

    ShaderProgram *basicShader;
    ShaderProgram *debugPointShader;
    ShaderProgram *mainBarShader;
    ShaderProgram *basicDebugShader;
    ShaderProgram *quadDebugShaderProgram;
    ShaderProgram *textRendererShader;

    unsigned int shader;
    unsigned int debugShader;
    unsigned int pointDebugShader;
    unsigned int quadDebugShader;
    unsigned int signalShader;
    unsigned int baseBarShader;

    // Basic Shader GLSL Variables
    unsigned int isOuterCircle;
    unsigned int isGlowCircleLocation;
    unsigned int isGlowWhite;
    unsigned int moveTransformLoc;
    unsigned int ourColorLoc;
    unsigned int projectionLoc;
    unsigned int outColorLoc;
    unsigned int isInsideOut;

    // Basic Bar GLSL Variables
    unsigned int isMiddleBars;
    unsigned int isTwistedTapered;
    unsigned int barTypeLoc;
    unsigned int transformLocBar;
    unsigned int projectionLocBar;
    unsigned int outColorLocBar;

    // Text Renderer GLSL Variables
    unsigned int textProjectionLoc;
    unsigned int textTransformLoc;
    unsigned int textColorLoc;

    unsigned int isNeedleLoc;
    unsigned int taperedMinWidth;
    unsigned int taperedMaxWidth;
    unsigned int isNeedleFragmentLoc;
    unsigned int isPivotCricleLinesLoc;

    // Point Debug GLSL Variables
    unsigned int debugPointProjectLoc;

    std::string textRendVertexShaderPath;
    std::string textRendFragmentShaderPath;

    // Tachometer Number Coords
    std::vector<Point> rpmNumbersCoords;
    std::vector<float> rpmNumberCoordsX;
    std::vector<float> rpmNumberCoordsY;
    std::vector<int> rpmNumbers;

    // Speedometer Number Coords
    std::vector<Point> speedometerCoords;
    std::vector<float> speedometerNumberCoordsX;
    std::vector<float> speedometerNumberCoordsY;
    std::vector<int> speedometerNumbers;

    // Text Renderer
    TextRenderer *textRenderer;

    Circle outerCircleData;
    Component outerCircle;

    Circle outerCircleShadowData;
    Component outerCircleShadow;

    Circle outerCircleRedShadowData;
    Component outerCircleRedShadow;

    std::vector<float> whiteBaseBars;
    Component whiteBasePointers;

    std::vector<float> redBaseBars;
    Component redBasePointers;

    Component whiteMiddlePointers;
    Component redMiddlePointers;

    Component whiteMiddleSmallPointers;
    Component redMiddleSmallPointers;

    Component rpmNeedle;
    Component gaugeNeedle;
    Component needleBehindLine;
    Component RPMPointerInnerBackLineDebug;
    Component needleFrontLine;
    Circle innerCircleRightArcData;
    Component innerCircleRightArc;

    Circle innerCircleLeftArcData;
    Component innerCircleLeftArc;

    Circle speedometerOuterCircleData;
    Component speedometerOuterCircle;

    Circle speedometerOuterCircleShadowData;
    Component speedometerOuterCircleShadow;

    unsigned int speedometerWhiteBaseBarNubmer = 10;
    Component speedometerWhiteBaseBars;

    unsigned int speedometerWhiteMiddleBarNubmer = 200;
    Component speedometerWhiteMiddleBars;

    unsigned int speedometerWhiteSmallMiddleBarNumber = 200;
    Component speedometerWhiteSmallMiddleBars;

    Component speedometerPointer;
    Component speedometerPointerInnerBackLine;
    Component speedometerPointerInnerBackLineDebug;
    Component speedometerPointerInnerFrontLine;

    glm::vec3 moveToLastQuarterVec;
    glm::vec3 quarterScreenToRightOffset;
    glm::vec3 quarterScreenToLeftOffset;
    glm::vec3 moveToFirstQuarterVec;
    glm::vec3 moveToHalfVec;
    glm::vec3 moveRPMInnerRightCirlce;
    glm::vec3 moveRPMInnerLeftCirlce;
    glm::mat4 orthoProjectionMatrix;
    glm::mat4 RPM_Transform;
    glm::mat4 RPMNumberTransform;
    glm::mat4 RPMInnerCircleRightTransform;
    glm::mat4 RPMInnerCircleLeftTransform;
    glm::mat4 speedometerTransform;

    // These are the transforms for the pivot point circle
    glm::mat4 RPMInnerCircleTransform;    
    glm::mat4 speedometerInnerCircleTransform;

    // Speedometer Needle Circle Shadow
    Circle needleCircleShadowData;
    Component needleCircleShadow;

    // RPM Needle Circle Shadow
    Circle rpmNeedleCircleShadowData;
    Component rpmNeedleCircleShadow;

    Circle speedometerNeedleEffectCircle;
    Component speedometerNeedleEffectComponent;


public:
    //ClusterGLCaller();
    ClusterGLCaller(float windowWidth, float windowHeight);
    void draw(float i);
    void drawSpeedometerNeedle(float rpm);
    void drawRpmNeedle(float rpm);
    void drawRpmNumbers();
    void drawSpeedometerNumbers();

    void drawNeedleComponent(glm::mat4 transform);
    void drawSpeedometerNeedleEffect(float rpm);
    void onWindowResize(float width, float height);
	
};
#endif