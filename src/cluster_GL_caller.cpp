#include "cluster_GL_caller.h"
#include "text_renderer.h"
#include "utils.h"

ClusterGLCaller::ClusterGLCaller(float windowWidth, float windowHeight){
    this->prepareShaders();
    //this->getGLSLVariables();
    this->prepareRPM();
    this->prepareSpeedometer();
    this->prepareNeedleComponent();
    this->prepareRpmNumbers();
    this->prepareSpeedometerNumbers();
    this->prepareDrawDebugQuad();

    // Initializing the Text Renderer
    this->textRenderer = new TextRenderer();

    this->WINDOW_WIDTH = windowWidth;
    this->WINDOW_HEIGTH = windowHeight;

    orthoProjectionMatrix = glm::ortho(0.0f, this->WINDOW_WIDTH, 0.0f, this->WINDOW_HEIGTH);
    // After projection is selected the translate can be used by using the pixel values.
    // Below moves to the middle of the screen
    moveToLastQuarterVec       = glm::vec3(this->WINDOW_WIDTH / 4.0f, 1.0f, 0.0f);
    quarterScreenToRightOffset = glm::vec3(this->WINDOW_WIDTH / 4.5f, 1.0f, 0.0f);
    quarterScreenToLeftOffset  = glm::vec3(-this->WINDOW_WIDTH / 4.5f, 1.0f, 0.0f);
    moveToFirstQuarterVec      = glm::vec3(-this->WINDOW_WIDTH / 4.0f, 1.0f, 0.0f);
    moveToHalfVec              = glm::vec3(this->WINDOW_WIDTH / 2.0f, this->WINDOW_HEIGTH / 2.0f, 0.0f);
    moveRPMInnerRightCirlce    = glm::vec3(10.0f, 1.0f, 0.0f);
    moveRPMInnerLeftCirlce     = glm::vec3(-10.0f, 1.0f, 0.0f);

    this->RPM_Transform = glm::translate(glm::mat4(1.0f), this->moveToHalfVec);
    // Below moves to the right side of the screen
    this->RPM_Transform = glm::translate(this->RPM_Transform, this->quarterScreenToRightOffset);
    this->RPM_Transform = glm::scale(this->RPM_Transform, glm::vec3(0.6f, 0.6f, 0.6f));

    this->RPMNumberTransform = glm::translate(glm::mat4(1.0f), this->moveToHalfVec);
    this->RPMNumberTransform = glm::translate(this->RPMNumberTransform, this->quarterScreenToRightOffset);
    this->RPMNumberTransform = glm::scale(this->RPMNumberTransform, glm::vec3(0.58, 0.58f, 0.0f));
    this->RPMInnerCircleTransform = glm::scale(this->RPM_Transform, glm::vec3(0.45f, 0.45f, 0.0f));

    this->speedometerTransform = glm::mat4(1.0f);
    this->speedometerTransform = glm::translate(this->speedometerTransform, this->moveToHalfVec);
    // Below moves to the left side of the screen
    this->speedometerTransform = glm::translate(this->speedometerTransform, this->quarterScreenToLeftOffset);
    this->speedometerTransform = glm::scale(this->speedometerTransform, glm::vec3(0.6f, 0.6f, 0.0f));
    this->speedometerInnerCircleTransform = glm::scale(this->speedometerTransform, glm::vec3(0.45f, 0.45f, 0.0f));
};

void ClusterGLCaller::prepareShaders(){

    std::string projectRootPath = getProjectRoot().string();
    std::string shadersDir = projectRootPath + "/res/shaders/";
    // The argument passed to the ShaderProgram is the key value of the config.json
    std::string basicShaderKey      = "basic_shader";
    std::string debugPointShaderKey = "debug_point_shader";
    std::string mainBarShaderKey    = "mainbar_shader";
    std::string debugShaderKey      = "debug_shader";
    std::string quadDebugShaderKey  = "quad_debug_shader";
    std::string textShaderKey       = "text_shader";

    basicShader             = new ShaderProgram(basicShaderKey);
    debugPointShader        = new ShaderProgram(debugPointShaderKey);
    mainBarShader           = new ShaderProgram(mainBarShaderKey);
    basicDebugShader        = new ShaderProgram(debugShaderKey);
    quadDebugShaderProgram  = new ShaderProgram(quadDebugShaderKey);
    textRendererShader      = new ShaderProgram(textShaderKey);

    // #######################  Basic Shader GLSL Variables #######################
    // The strings need an implicit casting to get rid of
    // (char*) warning: ISO C++ forbids converting a string constant to ‘char*’ [-Wwrite-strings]
    isOuterCircle        = basicShader->getUniformLocation((char*)"isOuterCircle");
    isGlowCircleLocation = basicShader->getUniformLocation((char*)"isGlowCircle");
    isGlowWhite          = basicShader->getUniformLocation((char*)"isGlowWhite");
    moveTransformLoc     = basicShader->getUniformLocation((char*)"transform");
    projectionLoc        = basicShader->getUniformLocation((char*)"projection");
    outColorLoc          = basicShader->getUniformLocation((char*)"outColor");
    isInsideOut          = basicShader->getUniformLocation((char*)"isInsideOut");

    // #######################  Bar Shader GLSL Variables #######################
    isMiddleBars         = mainBarShader->getUniformLocation((char*)"isMiddleBars");
    isTwistedTapered     = mainBarShader->getUniformLocation((char*)"isTwistedTapered");
    barTypeLoc           = mainBarShader->getUniformLocation((char*)"barType");
    transformLocBar      = mainBarShader->getUniformLocation((char*)"transform");
    projectionLocBar     = mainBarShader->getUniformLocation((char*)"projection");
    outColorLocBar       = mainBarShader->getUniformLocation((char*)"outColor");

    isNeedleLoc           = mainBarShader->getUniformLocation((char*)"isNeedle");
    taperedMaxWidth       = mainBarShader->getUniformLocation((char*)"maxWidth");
    taperedMinWidth       = mainBarShader->getUniformLocation((char*)"minWidth");
    isNeedleFragmentLoc   = mainBarShader->getUniformLocation((char*)"isNeedleFragment");

    // #######################  Basic Shader GLSL Variables #######################
    textProjectionLoc     = textRendererShader->getUniformLocation((char*)"projection");
    textTransformLoc      = textRendererShader->getUniformLocation((char*)"transNumbers");
    textColorLoc          = textRendererShader->getUniformLocation((char*)"textColor");

    // #######################  Debug Shader GLSL Variables #######################
    // Handle these vars
    debugPointProjectLoc    = debugPointShader->getUniformLocation((char*)"projection");
    
    this->shader           = basicShader->getShaderProgram();
    this->pointDebugShader = debugPointShader->getShaderProgram();
    this->baseBarShader    = mainBarShader->getShaderProgram();
    this->debugShader      = basicDebugShader->getShaderProgram();
    this->quadDebugShader  = quadDebugShaderProgram->getShaderProgram();

    // Shader Definition for Text Renderer for both RPM and Speedometer
    this->textRendVertexShaderPath = shadersDir + "text.vs";
    this->textRendFragmentShaderPath = shadersDir + "text.fs";
};

void ClusterGLCaller::onWindowResize(float width, float height){
    this->WINDOW_WIDTH = width;
    this->WINDOW_HEIGTH = height;
}

void ClusterGLCaller::prepareRPM(){
    std::vector<float> outerCircleVertices, shadowPointsVertices, redShadowPointVertices;

    outerCircleData = Circle(400.0f, false);
    outerCircleData.createCircle(outerCircleVertices);
    outerCircle = Component(outerCircleVertices);
    outerCircle.setVertexAttribPointer(0, 3, 5, (void*)0);

    outerCircleShadowData = Circle(315.0f, false);
    outerCircleShadowData.createArc(67, 270, shadowPointsVertices, 1, 85.0f);
    outerCircleShadow = Component(shadowPointsVertices);
    outerCircleShadow.setVertexAttribPointer(0, 3, 5, 0);
    outerCircleShadow.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
    
    outerCircleRedShadowData = Circle(325.0f, false);
    outerCircleRedShadowData.createArc(0, 67, redShadowPointVertices, 1, 85.0f);
    outerCircleRedShadow = Component(redShadowPointVertices);
    outerCircleRedShadow.setVertexAttribPointer(0, 3, 5, 0);
    outerCircleRedShadow.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
    
    // ###############################################################
    // #########           RPM Base Bar Coordinates          #########
    // ###############################################################
    unsigned int whiteRpmNumber = 5;
    std::vector<float> whiteBaseBars;
    whiteBaseBars = findMainBarVerts(67.0f, 270.0f, whiteRpmNumber, 320.0f, 60.0f, 3.0f);
    whiteBasePointers = Component(whiteBaseBars);
    whiteBasePointers.setVertexAttribPointer(0, 3, 5, 0);
    whiteBasePointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
    
    unsigned int redRpmNumber = 2;
    std::vector<float> redBaseBars;
    redBaseBars = findMainBarVerts(0.0f, 67.0f, redRpmNumber, 320.0f, 60.0f, 3.0f);
    redBasePointers = Component(redBaseBars);
    redBasePointers.setVertexAttribPointer(0, 3, 5, 0);
    redBasePointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // ###############################################################
    // #########          RPM Middle Bar Coordinates         #########
    // ###############################################################
	float whiteMiddleRpmCount = 100;
	std::vector<float> speedMiddleBars;
	speedMiddleBars = findMiddleBarsVerts(67.0f, 270.0f, whiteMiddleRpmCount, 348.0f, 45.0f, 3.0f, 20.0f);
	
	whiteMiddlePointers = Component(speedMiddleBars);
	whiteMiddlePointers.setVertexAttribPointer(0, 3, 5, 0);
	whiteMiddlePointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
	
	float redMiddleRpmCount = 40;
	std::vector<float> speedRedMiddleBars;
	speedRedMiddleBars = findMiddleBarsVerts(0.0f, 67.0f, redMiddleRpmCount, 348.0f, 45.0f, 3.0f, 20.0f);
	
	redMiddlePointers = Component(speedRedMiddleBars);
	redMiddlePointers.setVertexAttribPointer(0, 3, 5, 0);
	redMiddlePointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // ###############################################################
	// #########       RPM Middle Small Bar Coordinates      #########
	// ###############################################################
	float whiteMiddleSmallRpmCount = 100;
	std::vector<float> speedMiddleSmallBars;
	speedMiddleSmallBars = findMiddleBarsVerts(67.0f, 270.0f, whiteMiddleSmallRpmCount, 378.0f, 8.0f, 3.0f, 20.0f);
	
	whiteMiddleSmallPointers = Component(speedMiddleSmallBars);
	whiteMiddleSmallPointers.setVertexAttribPointer(0, 3, 5, 0);
	whiteMiddleSmallPointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
	
	float redMiddleSmallRpmCount = 40;
	std::vector<float> redSpeedMiddleSmallBars;
	redSpeedMiddleSmallBars = findMiddleBarsVerts(0.0f, 67.0f, redMiddleSmallRpmCount, 378.0f, 8.0f, 3.0f, 20.0f);
	
	redMiddleSmallPointers = Component(redSpeedMiddleSmallBars);
	redMiddleSmallPointers.setVertexAttribPointer(0, 3, 5, 0);
	redMiddleSmallPointers.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // ###############################################################
	// #########          RPM Needle Circle Shadow           #########
	// ###############################################################
    std::vector<float> rpmNeedleCircleShadowVertices;
    rpmNeedleCircleShadowData = Circle(70.0f, false);
	rpmNeedleCircleShadowData.createCircle(rpmNeedleCircleShadowVertices, 65.0f);
	rpmNeedleCircleShadow = Component(rpmNeedleCircleShadowVertices);
	rpmNeedleCircleShadow.setVertexAttribPointer(0, 3, 5, 0);
	rpmNeedleCircleShadow.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
};

void ClusterGLCaller::drawRMPComponent(){
    //https://www.reddit.com/r/askmath/comments/11o7vta/whats_the_difference_between_an_ellipse_and_an/
    basicShader->useShader();
    basicShader->setUniformMatrix4fv(projectionLoc, this->orthoProjectionMatrix);
    basicShader->setUniformMatrix4fv(moveTransformLoc, this->RPM_Transform);
    basicShader->setUniform1f(isOuterCircle, 1.0f);

    basicShader->setUniform1f(isGlowCircleLocation, false);
    outerCircle.draw(6*3*359);

    basicShader->setUniform1f(isGlowCircleLocation, true);
    basicShader->setUniform1f(isGlowWhite, true);
    outerCircleShadow.draw(6*3*315);

    basicShader->setUniform1f(isGlowCircleLocation, true);
    basicShader->setUniform1f(isGlowWhite, false);
    outerCircleRedShadow.draw(6*3*45);

    // ####################   RPM Base Bar Components     ####################
    mainBarShader->useShader();
    mainBarShader->setUniformMatrix4fv(transformLocBar, this->RPM_Transform);
    mainBarShader->setUniformMatrix4fv(projectionLocBar, this->orthoProjectionMatrix);
    mainBarShader->setUniform1f(isMiddleBars, 1.0f);

    mainBarShader->setUniform1f(barTypeLoc, 1.0f);
    whiteBasePointers.draw(6*3*159);

    mainBarShader->setUniform1f(barTypeLoc, 1.1f);
    redBasePointers.draw(6*3*159);

    // ####################     Middle Bar Components     ####################
    mainBarShader->setUniform1f(barTypeLoc, 1.0f);
    whiteMiddlePointers.draw(6*3*159);

    mainBarShader->setUniform1f(barTypeLoc, 1.1f);
    redMiddlePointers.draw(6*3*159);

    // ####################    Small Middle Bar Components     ####################
    mainBarShader->setUniform3f(outColorLocBar, glm::vec3(1.0f, 1.0f, 1.0f));
    mainBarShader->setUniform1f(barTypeLoc, 2.0f);
    whiteMiddleSmallPointers.draw(6*3*159);

    mainBarShader->setUniformMatrix4fv(transformLocBar, this->RPM_Transform);
    mainBarShader->setUniform3f(outColorLocBar, glm::vec3(0.95f, 0.0f, 0.0f));
    mainBarShader->setUniform1f(barTypeLoc, 2.0f);
    redMiddleSmallPointers.draw(6*3*159);

    // ############################# Inner Circle #############################
    basicShader->useShader();
    basicShader->setUniformMatrix4fv(moveTransformLoc, this->RPMInnerCircleTransform);
    basicShader->setUniform4f(outColorLoc, glm::vec4(0.50f, 0.50f, 0.50f, 0.50f));
    basicShader->setUniform1f(isGlowCircleLocation, false);
    outerCircle.draw(6*3*360);

    basicShader->setUniform1f(isGlowCircleLocation, false);
    basicShader->setUniform4f(outColorLoc, glm::vec4(0.0f));
    basicShader->setUniform1f(isInsideOut, false);

    unsigned int debugMoveTransformLoc     = RPMPointerInnerBackLineDebug.getUniformLocation((char*)"transform");
    unsigned int debugProjectionLoc        = RPMPointerInnerBackLineDebug.getUniformLocation((char*)"projection");
    this->RPMPointerInnerBackLineDebug.useShader();
    this->RPMPointerInnerBackLineDebug.bindVertexArray();
    //this->RPMPointerInnerBackLineDebug.setUniform1f(isGlowCircleLocation, false);
    //this->RPMPointerInnerBackLineDebug.setUniform1f(isGlowWhite, false);
    this->RPMPointerInnerBackLineDebug.setUniformMatrix4fv(debugProjectionLoc, this->orthoProjectionMatrix);
    this->RPMPointerInnerBackLineDebug.setUniformMatrix4fv(debugMoveTransformLoc, glm::mat4(1.0f));
    this->RPMPointerInnerBackLineDebug.draw(2*3);
};

void ClusterGLCaller::prepareSpeedometer(){
    std::vector<float> speedometerOuterCircleVertices, speedometerShadowPointsVertices, speedometerRedShadowPointVertices;

    speedometerOuterCircleData = Circle(400.0f, false);
    speedometerOuterCircleData.createCircle(speedometerOuterCircleVertices);
    speedometerOuterCircle = Component(speedometerOuterCircleVertices);
    speedometerOuterCircle.setVertexAttribPointer(0, 3, 5, (void*)0);

    speedometerOuterCircleShadowData = Circle(315.0f, false);
	speedometerOuterCircleShadowData.createArc(0.0f, 270.0f, speedometerShadowPointsVertices, 1, 85.0f);
	speedometerOuterCircleShadow = Component(speedometerShadowPointsVertices);
	speedometerOuterCircleShadow.setVertexAttribPointer(0, 3, 5, 0);
	speedometerOuterCircleShadow.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

	// ###############################################################
	// #########          Speed Base Bar Coordinates         #########
	// ###############################################################
	std::vector<float> whiteSpeedBaseBars;
	whiteSpeedBaseBars = findMainBarVerts(0.0f, 270.0f, this->speedometerWhiteBaseBarNubmer, 340.0f, 50.0f, 3.0f);
	speedometerWhiteBaseBars = Component(whiteSpeedBaseBars);
	speedometerWhiteBaseBars.setVertexAttribPointer(0, 3, 5, 0);
	speedometerWhiteBaseBars.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

	// ###############################################################
	// #########      Speedometer Middle Bar Coordinates     #########
	// ###############################################################
	std::vector<float> whiteSpeedMiddleBars;
	whiteSpeedMiddleBars = findMiddleBarsVerts(0.0f, 270.0f, speedometerWhiteMiddleBarNubmer, 360.0f, 32.0f, 3.0f, 20.0f);
    
	speedometerWhiteMiddleBars = Component(whiteSpeedMiddleBars);
	speedometerWhiteMiddleBars.setVertexAttribPointer(0, 3, 5, 0);
	speedometerWhiteMiddleBars.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

	// ###############################################################
	// #########   Speedometer Small Middle Bar Coordinates  #########
	// ###############################################################
	std::vector<float> speedMiddleSmallBars;
	speedMiddleSmallBars = findMiddleBarsVerts(0.0f, 270.0f, this->speedometerWhiteSmallMiddleBarNumber, 380.0f, 8.0f, 2.3f, 20.0f);
	
	speedometerWhiteSmallMiddleBars = Component(speedMiddleSmallBars);
	speedometerWhiteSmallMiddleBars.setVertexAttribPointer(0, 3, 5, 0);
	speedometerWhiteSmallMiddleBars.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // ###############################################################
	// #########      Speedometer Needle Effect Circle       #########
	// ###############################################################
    std::vector<float> speedometerNeedleEffectCircleVertices;
    speedometerNeedleEffectCircle = Circle(380.0f, false);
    speedometerNeedleEffectCircle.createArc(270.0f, 0.0f, speedometerNeedleEffectCircleVertices, -1, 7.0f);
    speedometerNeedleEffectComponent = Component(speedometerNeedleEffectCircleVertices);
	speedometerNeedleEffectComponent.setVertexAttribPointer(0, 3, 5, 0);
	speedometerNeedleEffectComponent.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
};

void ClusterGLCaller::drawSpeedometerComponent(float rpm){
    basicShader->useShader();
    basicShader->setUniformMatrix4fv(projectionLoc, this->orthoProjectionMatrix);
    basicShader->setUniform1f(isOuterCircle, true);
    basicShader->setUniform1f(isOuterCircle, 1.0f);
    basicShader->setUniformMatrix4fv(moveTransformLoc, this->speedometerTransform);
    basicShader->setUniform1f(isGlowCircleLocation, false);
    speedometerOuterCircle.draw(6*3*359);

    basicShader->setUniform1f(isGlowCircleLocation, true);
    basicShader->setUniform1f(isGlowWhite, true);
    speedometerOuterCircleShadow.draw(3*2*315);

    // Below belongs to the Base Bars, therefore, will be uses the same shader
    mainBarShader->useShader();
    mainBarShader->setUniform1f(isMiddleBars, 1.0f);
    mainBarShader->setUniformMatrix4fv(transformLocBar, this->speedometerTransform);
    mainBarShader->setUniform1f(barTypeLoc, 1.0f);
    speedometerWhiteBaseBars.draw(3*2*159);

    // this->speedometerWhiteMiddleBars.setUniform1f(isMiddleBars, true);
    mainBarShader->setUniform1f(isMiddleBars, 1.0f);
    mainBarShader->setUniformMatrix4fv(transformLocBar, this->speedometerTransform);
    mainBarShader->setUniform1f(barTypeLoc, 1.0f); // Somewhere it is written like 2.0 check here again
    speedometerWhiteMiddleBars.draw(6*3*159);

    // this->speedometerWhiteSmallMiddleBars.setUniform1f(isMiddleBars, true);
    mainBarShader->setUniform1f(isMiddleBars, 1.0f);
    mainBarShader->setUniformMatrix4fv(transformLocBar, this->speedometerTransform);
    mainBarShader->setUniform3f(outColorLocBar, glm::vec3(1.0f, 1.0f, 1.0f));
    mainBarShader->setUniform1f(barTypeLoc, 2.0f); // Somewhere it is written like 2.0 check here again
    speedometerWhiteSmallMiddleBars.draw(3*2*190);

    // ###############################################################
	// #########    Speedometer Needle Circle Effect Draw    #########
	// ###############################################################

    // ##################       Inner Circle        ##################
    basicShader->useShader();
    basicShader->setUniformMatrix4fv(moveTransformLoc, speedometerInnerCircleTransform);
    basicShader->setUniform4f(outColorLoc, glm::vec4(0.50f, 0.50f, 0.50f, 0.50f));
    basicShader->setUniform1f(isGlowCircleLocation, false);
    speedometerOuterCircle.draw(6*3*360);

    basicShader->setUniform1f(isOuterCircle, true);
    basicShader->setUniform1f(isOuterCircle, 1.0f);
    basicShader->setUniform4f(outColorLoc, glm::vec4(0.95f, 0.95f, 0.95f, 1.0f));
    basicShader->setUniformMatrix4fv(moveTransformLoc, this->speedometerTransform);
    basicShader->setUniform1f(isGlowCircleLocation, false); 
    speedometerNeedleEffectComponent.draw(3*2*rpm);
    // TO-DO: Handle the reseting 

};

void ClusterGLCaller::prepareNeedleComponent(){
	// ###############################################################
	// #########               Needle Vertices               #########
	// ###############################################################
	std::vector<float> gaugeNeedleVerts;
    glm::vec3 pivotPointerStartPos {0.0f, 80.0f, 0.0f};
    glm::vec3 pivotPointerEndPos {0.0f, -370.0f, 0.0f};
    float pivotPointerThickness = 18.0f;
    createLineWithQuads(pivotPointerStartPos, pivotPointerEndPos, pivotPointerThickness, gaugeNeedleVerts);

    gaugeNeedle = Component(gaugeNeedleVerts);
	gaugeNeedle.setVertexAttribPointer(0, 3, 5, 0);
	gaugeNeedle.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

	// ###############################################################
	// #########                Needle Circle                #########
	// ###############################################################
    std::vector<float> innerCricleRightArchVertices, innerCircleLeftArchVertices;
    float pivotCircleRadius = 50.0f;
    float pivotCircleLineThickness = 20.0f;
    innerCircleRightArcData = Circle(pivotCircleRadius, false);
    //innerCircleRightArcData.createArc(0, 90, innerCricleRightArchVertices, 3.5f);
    //innerCircleRightArcData.createArc(0, 70, innerCricleRightArchVertices, 3.5f);
    //innerCircleRightArcData.createArc(290, 360, innerCricleRightArchVertices, 3.5f);
    innerCircleRightArcData.createArc(290, 70, innerCricleRightArchVertices, 1, 3.5f);
    innerCircleRightArc = Component(innerCricleRightArchVertices);
    innerCircleRightArc.setVertexAttribPointer(0, 3, 5, 0);
    innerCircleRightArc.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    innerCircleLeftArcData = Circle(pivotCircleRadius, false);
    //innerCircleLeftArcData.createArc(0, 90, innerCircleLeftArchVertices, 3.5f);
    innerCircleLeftArcData.createArc(110, 250, innerCircleLeftArchVertices, 1, 3.5f);
    innerCircleLeftArc = Component(innerCircleLeftArchVertices);
    innerCircleLeftArc.setVertexAttribPointer(0, 3, 5, 0);
    innerCircleLeftArc.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // RightArc Lines
    std::vector<float> RPMPointerInnerBackLineVertices;
    std::vector<float> RPMPointerInnerBackLineDebugVertices;
    float pivotCircleLinesOffset = pivotCircleRadius - 2;

    // Pivot Circle Upper Lines
    glm::vec3 startCoordsUpperRightArcLine {pivotCircleLinesOffset * cos(degreeToRad(70.0f)),
                                       pivotCircleLinesOffset * sin(degreeToRad(70.0f)),
                                       0.0f};

    glm::vec3 endCoordsUpperRightArcLine {pivotCircleLinesOffset * cos(degreeToRad(70.0f)),
                                     pivotCircleLinesOffset * sin(degreeToRad(70.0f)) + 35.0f,
                                     0.0f};

    glm::vec3 startCoordsUpperLeftArcLine {pivotCircleLinesOffset * cos(degreeToRad(110.0f)),
                                       pivotCircleLinesOffset * sin(degreeToRad(110.0f)),
                                       0.0f};

    glm::vec3 endCoordsUpperLeftArcLine {pivotCircleLinesOffset * cos(degreeToRad(110.0f)),
                                     pivotCircleLinesOffset * sin(degreeToRad(110.0f)) + 35.0f,
                                     0.0f};

    // Old way calculating
    //calcPointerCoords(48 * cos(degreeToRad(70.0f)), 48 * sin(degreeToRad(70.0f)), 90, 45, 0, 7, RPMPointerInnerBackLineVertices);
    //calcPointerCoords(48 * cos(degreeToRad(110.0f)), 48 * sin(degreeToRad(110.0f)), 90, 45, 0, 7, RPMPointerInnerBackLineVertices);

    createLineWithQuads(startCoordsUpperRightArcLine, endCoordsUpperRightArcLine, pivotCircleLineThickness, RPMPointerInnerBackLineVertices);
    createLineWithQuads(startCoordsUpperLeftArcLine, endCoordsUpperLeftArcLine, pivotCircleLineThickness, RPMPointerInnerBackLineVertices);
    
    needleBehindLine = Component(RPMPointerInnerBackLineVertices);
	needleBehindLine.setVertexAttribPointer(0, 3, 5, 0);
	needleBehindLine.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
    
    // LeftArc Lines
    std::vector<float> RPMPointerInnerForwardLineVertices;
    // Pivot Circle Bottom Lines
    glm::vec3 startCoordsBottomRightArcLine {pivotCircleLinesOffset * cos(degreeToRad(250.0f)),
                                             pivotCircleLinesOffset * sin(degreeToRad(250.0f)),
                                             0.0f};

    glm::vec3 endCoordsBottomRightArcLine {pivotCircleLinesOffset * cos(degreeToRad(250.0f)),
                                           pivotCircleLinesOffset * sin(degreeToRad(250.0f)) - 75.0f,
                                           0.0f};

    glm::vec3 startCoordsBottomLeftArcLine {pivotCircleLinesOffset * cos(degreeToRad(290.0f)),
                                            pivotCircleLinesOffset * sin(degreeToRad(290.0f)),
                                            0.0f};

    glm::vec3 endCoordsBottomLeftArcLine {pivotCircleLinesOffset * cos(degreeToRad(290.0f)),
                                          pivotCircleLinesOffset * sin(degreeToRad(290.0f)) - 75.0f,
                                          0.0f};

    // Old way calculating
    //calcPointerCoords(48 * cos(degreeToRad(250.0f)), 48 * sin(degreeToRad(250.0f)), 90, 0, 75, 7, RPMPointerInnerForwardLineVertices);
    //calcPointerCoords(48 * cos(degreeToRad(290.0f)), 48 * sin(degreeToRad(290.0f)), 90, 0, 75, 7, RPMPointerInnerForwardLineVertices);
    createLineWithQuads(startCoordsBottomRightArcLine, endCoordsBottomRightArcLine, pivotCircleLineThickness, RPMPointerInnerForwardLineVertices);
    createLineWithQuads(startCoordsBottomLeftArcLine, endCoordsBottomLeftArcLine, pivotCircleLineThickness, RPMPointerInnerForwardLineVertices);

    needleFrontLine = Component(RPMPointerInnerForwardLineVertices);
	needleFrontLine.setVertexAttribPointer(0, 3, 5, 0);
	needleFrontLine.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));

    // ###############################################################
	// #########      Speedometer Needle Circle Shadow       #########
	// ###############################################################
    std::vector<float> needleCircleShadowVertices;
    needleCircleShadowData = Circle(70.0f, false);
	needleCircleShadowData.createCircle(needleCircleShadowVertices, 65.0f);
	needleCircleShadow = Component(needleCircleShadowVertices);
	needleCircleShadow.setVertexAttribPointer(0, 3, 5, 0);
	needleCircleShadow.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
};

void ClusterGLCaller::drawNeedleComponent(glm::mat4 needleRotation){
    // Circle around the center of the needle
    basicShader->useShader();
    basicShader->setUniformMatrix4fv(moveTransformLoc, needleRotation);
    basicShader->setUniformMatrix4fv(projectionLoc, this->orthoProjectionMatrix);
    basicShader->setUniform1f(isGlowCircleLocation, false);
    basicShader->setUniform1f(isGlowWhite, false);

    innerCircleRightArc.draw(6*3*70);
    innerCircleLeftArc.draw(6*3*70);

    // ###############################################################
	// #############     Needle Circle Shadow Draw      #############
	// ###############################################################
    basicShader->setUniform1f(isGlowCircleLocation, false);
    basicShader->setUniform1f(isGlowWhite, false);
    basicShader->setUniformMatrix4fv(moveTransformLoc, needleRotation);
    basicShader->setUniform4f(outColorLoc, glm::vec4(1.0f));
    basicShader->setUniform1f(isInsideOut, true);
    needleCircleShadow.draw(3*2*360);

    //Resetting value for RPM draw call to be correct
    basicShader->setUniform1f(isInsideOut, false);

    mainBarShader->useShader();
    mainBarShader->setUniformMatrix4fv(transformLocBar, needleRotation);
    mainBarShader->setUniformMatrix4fv(projectionLocBar, this->orthoProjectionMatrix);

    mainBarShader->setUniform1f(isNeedleLoc, 1.0f);
    mainBarShader->setUniform1f(barTypeLoc, 2.5f);
    mainBarShader->setUniform1f(isNeedleFragmentLoc, 1.0f);
    mainBarShader->setUniform1f(taperedMaxWidth, 0.250f);
    mainBarShader->setUniform1f(taperedMinWidth, 0.250f);
    gaugeNeedle.draw(6*3*1);

    // Back Lines
    mainBarShader->setUniform1f(barTypeLoc, 2.1f);
    mainBarShader->setUniform1f(isTwistedTapered, 0.0f);
    mainBarShader->setUniform1f(taperedMaxWidth, 0.12f);
    mainBarShader->setUniform1f(taperedMinWidth, 0.30f);
    needleBehindLine.draw(6*3*1);

    // Front Lines
    mainBarShader->setUniform1f(barTypeLoc, 2.1f);
    mainBarShader->setUniformMatrix4fv(transformLocBar, needleRotation);
    mainBarShader->setUniform1f(isTwistedTapered, 0.0f);   
    mainBarShader->setUniform1f(taperedMaxWidth, 0.1f);
    mainBarShader->setUniform1f(taperedMinWidth, 0.275f);
    needleFrontLine.draw(3*2*2);
};

void ClusterGLCaller::drawSpeedometerNeedle(float rpm){   
    // ####################     Speedometer Needle Components     ####################
    glm::mat4 speedometerNeedleTransform = glm::mat4(1.0f);
    speedometerNeedleTransform = glm::rotate(this->speedometerTransform, glm::radians(-rpm), glm::vec3(0.0f, 0.0f, 1.0f));
    drawNeedleComponent(speedometerNeedleTransform);
};

void ClusterGLCaller::drawRpmNeedle(float rpm){
    // ####################         RPM Needle Components         ####################
    glm::mat4 rpmNeedleTransform = glm::mat4(1.0f);
    rpmNeedleTransform = glm::rotate(RPM_Transform, glm::radians(-rpm), glm::vec3(0.0f, 0.0f, 1.0f));
    drawNeedleComponent(rpmNeedleTransform);
};

void ClusterGLCaller::prepareRpmNumbers(){

    // ###############################################################
	// #########           RPM Numbers Coordinates           #########
	// ###############################################################
	int safeRmpNumberCount = 7;
	//this->rpmNumbersCoords = findCircularCoords(400.0f, 400.0f, 100.0f, safeRmpNumberCount, 67.0f, 270.0f);
    this->rpmNumbersCoords = findCircularCoords(0.0f, 0.0f, 280.0f, safeRmpNumberCount, 0.0f, 270.0f);

    for (Point point : this->rpmNumbersCoords){
        // TO-DO Handle the aspect ratio here!
        //float x = normalize_value(point.x, -1.0, 1.0, 0, this->WINDOW_WIDTH);
        //float y = normalize_value(point.y, -1.0, 1.0, 0, this->WINDOW_HEIGTH);
        this->rpmNumberCoordsX.push_back(point.x);
        this->rpmNumberCoordsY.push_back(point.y);
        // DEBUG
        //std::cout << "X Value: " << std::fixed << x << "Y Value: " << y << std::endl;
        //std::cout << "Point X: " << point.x << "Point Y:" << point.y << std::endl;
    }

    for (int i = 0; i <= RPM_LIMIT; i = i + RPM_RANGE){
        this->rpmNumbers.push_back(i);
    }

};

void ClusterGLCaller::drawRpmNumbers(){

    // IF the this->textRendVertexShader.c_str() defined in earlier of the class constructor,
    // it can cause dangling pointer issue, since the string wiped out once it is out of scope

    /*
    textRendererShader->useShader();
    textRendererShader->setUniformMatrix4fv(textProjectionLoc, this->orthoProjectionMatrix);
    textRendererShader->setUniformMatrix4fv(textTransformLoc, this->RPM_Transform);
    */
    glm::vec3 textColor = glm::vec3(1.0f, 1.0f, 1.0f);
    
    //textRenderer->renderText(100, 100, "Testing", this->orthoProjectionMatrix, this->RPM_Transform, textColor);

    for (int index = 0; index < this->rpmNumberCoordsX.size(); ++index)
    {   
        int rpmNumber = this->rpmNumbers[index];
        std::string rpmNumberString = std::to_string(rpmNumber);

        float x = this->rpmNumberCoordsX[index];
        float y = this->rpmNumberCoordsY[index];
        
        if (index < 5){
            textColor = glm::vec3(1.0f, 1.0f, 1.0f);
        }
        else {
            textColor = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        //glUniform3fv(textColorLoc, 1, glm::value_ptr(textColor));
        //textRenderer->renderText(x, y, rpmNumberString, );
        textRenderer->renderText(x, y, rpmNumberString, this->orthoProjectionMatrix, this->RPM_Transform, textColor, 0.0f, 0.0f);
        //std::cout << "X:" << x << "Y:" << y << std::endl;
        // While location adjustments take into consideration for the 1.0f scale parameter below!
               
    }

    // Below code is for debugging purpose, it draws points
    /*
    for (int index = 0; index < this->rpmNumberCoordsX.size(); ++index)
    {   
        int rpmNumber = this->rpmNumbers[index];
        std::string rpmNumberString = std::to_string(rpmNumber);

        float x = this->rpmNumberCoordsX[index];
        float y = this->rpmNumberCoordsY[index];
        //std::cout << "X:" << x << "Y:" << y << std::endl;
        // While location adjustments take into consideration for the 1.0f scale parameter below!
        renderText.RenderText(numberShader, rpmNumberString, x, y, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));


        Component debug_point = Component(std::vector<float>{x, y});
        debug_point.setVertexAttribPointer(0, 2, 2, (void*)0);
        debug_point.setShader(this->debugShader);
        
        glEnable(GL_PROGRAM_POINT_SIZE);

        GLint modelLoc = glGetUniformLocation(this->debugShader, "model");
        GLint projLoc  = glGetUniformLocation(this->debugShader, "projection");

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(this->WINDOW_WIDTH / 2.0f, this->WINDOW_HEIGTH / 2.0f, 0.0f));
        model = glm::translate(model, glm::vec3(this->WINDOW_WIDTH / 4.0f, 1.0f, 0.0f));
        //model = glm::scale(model, glm::vec3(1.0f, 1.0f, 0.0f));

        // It seems glm::ortho handles with aspect ratio
        // https://www.reddit.com/r/computer raphics/comments/7nidgn/opengl_es_20_what_is_the_link_between_projection/
        // https://stackoverflow.com/a/48430215
        // https://www.scratchapixel.com/lessons/3d-basic-rendering/perspective-and-orthographic-projection-matrix/orthographic-projection-matrix.html
        // https://nalgebra.org/docs/user_guide/projections/
        glm::mat4 projection = glm::ortho(
            0.0f, (float)this->WINDOW_WIDTH,
            0.0f, (float)this->WINDOW_HEIGTH
        );
        debug_point.useShader();
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(projLoc,  1, GL_FALSE, glm::value_ptr(projection));

        debug_point.drawPoint(1);
        
    }
    */ 
}

void ClusterGLCaller::prepareSpeedometerNumbers(){

    // ###############################################################
	// #########       Speedometer Numbers Coordinates       #########
	// ###############################################################
	int speedometerInterval = 10;
    speedometerCoords = findCircularCoords(0.0f, 0.0f, 280.0f, speedometerInterval, 0.0f, 270.0f);

    for (Point point : speedometerCoords){
        // TO-DO Handle the aspect ratio here!
        //float x = normalize_value(point.x, -1.0, 1.0, 0, this->WINDOW_WIDTH);
        //float y = normalize_value(point.y, -1.0, 1.0, 0, this->WINDOW_HEIGTH);
        
        float angle = atan2(point.y - 0.0f, point.x - 0.0f);
        float x_offset = cos(angle) * 15.0f;
        float y_offset = sin(angle) * 30.0f;
        
        speedometerNumberCoordsX.push_back(point.x);
        speedometerNumberCoordsY.push_back(point.y);
        // DEBUG
        //std::cout << "X Value: " << std::fixed << x << "Y Value: " << y << std::endl;
        //std::cout << "Point X: " << point.x << "Point Y:" << point.y << std::endl;
    }

    for (int i = 0; i <= SPEEDOMETER_LIMIT; i = i + SPEEDOMETER_RANGE){
        speedometerNumbers.push_back(i);
    }

};

void ClusterGLCaller::drawSpeedometerNumbers(){

    //textRendererShader->useShader();
    //glUniformMatrix4fv(textProjectionLoc, 1, GL_FALSE, glm::value_ptr(this->orthoProjectionMatrix));
    //textRendererShader->setUniformMatrix4fv(textTransformLoc, this->speedometerTransform);
    //glm::vec3 textColor = glm::vec3(1.0f, 1.0f, 1.0f);

    
    /*
    for (int index = 0; index < this->speedometerNumberCoordsX.size(); ++index)
    {   
        int speedometerNumber = this->speedometerNumbers[index];
        std::string speedometerNumberString = std::to_string(speedometerNumber);

        float x = this->speedometerNumberCoordsX[index];
        float y = this->speedometerNumberCoordsY[index];
        //std::cout << "X:" << x << "Y:" << y << std::endl;
        // While location adjustments take into consideration for the 1.0f scale parameter below!
        renderText.RenderText(numberShader, speedometerNumberString, x, y, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));        
    }
    */

    // Below code is for debugging purpose, it draws points

    
    for (int index = 0; index < this->speedometerNumberCoordsX.size(); ++index)
    {   
        int speedometerNumber = this->speedometerNumbers[index];
        std::string speedometerNumberString = std::to_string(speedometerNumber);

        float x = this->speedometerNumberCoordsX[index];
        float y = this->speedometerNumberCoordsY[index];

        //glUniform3fv(textColorLoc, 1, glm::value_ptr(textColor));
        textRenderer->renderText(x, y, speedometerNumberString, this->orthoProjectionMatrix, this->speedometerTransform, glm::vec3(1.0, 1.0f, 1.0f), 15.0f, 15.0f);

        //std::cout << "X:" << x << "Y:" << y << std::endl;
        // While location adjustments take into consideration for the 1.0f scale parameter below!
        //renderText.RenderText(numberShader, speedometerNumberString, x, y, 0.90f, glm::vec3(1.0f, 1.0f, 1.0f));

        /*
        Component debug_point = Component(std::vector<float>{x, y});
        debug_point.setVertexAttribPointer(0, 2, 2, (void*)0);
        debug_point.setShader(this->pointDebugShader);
        
        glEnable(GL_PROGRAM_POINT_SIZE);

        GLint modelLoc = glGetUniformLocation(this->pointDebugShader, "model");
        GLint projLoc  = glGetUniformLocation(this->pointDebugShader, "projection");

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(this->WINDOW_WIDTH / 2.0f, this->WINDOW_HEIGTH / 2.0f, 0.0f));
        model = glm::translate(model, glm::vec3(this->WINDOW_WIDTH / 4.0f, 1.0f, 0.0f));
        //model = glm::scale(model, glm::vec3(1.0f, 1.0f, 0.0f));

        // It seems glm::ortho handles with aspect ratio
        // https://www.reddit.com/r/computer raphics/comments/7nidgn/opengl_es_20_what_is_the_link_between_projection/
        // https://stackoverflow.com/a/48430215
        // https://www.scratchapixel.com/lessons/3d-basic-rendering/perspective-and-orthographic-projection-matrix/orthographic-projection-matrix.html
        // https://nalgebra.org/docs/user_guide/projections/
        glm::mat4 projection = glm::ortho(
            0.0f, (float)this->WINDOW_WIDTH,
            0.0f, (float)this->WINDOW_HEIGTH
        );
        debug_point.useShader();
        
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(this->speedometerTransform));
        glUniformMatrix4fv(projLoc,  1, GL_FALSE, glm::value_ptr(this->orthoProjectionMatrix));

        // Comment it out once want to debug
        debug_point.drawPoint(1);
        */
    }
}

void ClusterGLCaller::prepareDebugDrawer(std::vector<float> xyCoords){
    // TO-DO: Update this code to be able to update buffer
    debugPoint = Component(xyCoords);
    debugPoint.setVertexAttribPointer(0, 2, 2, (void*)0);
}

void ClusterGLCaller::drawDebugPoint(){
    debugPointShader->useShader();
    //glEnable(GL_PROGRAM_POINT_SIZE);    
    debugPointShader->setUniformMatrix4fv(debugPointProjectLoc, this->orthoProjectionMatrix);
    debugPoint.drawPoint(1);
}

void ClusterGLCaller::drawDebugTriangle(){

    glClearColor(0.10, 0.10, 0.10, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        void main() {
            gl_Position = vec4(aPos, 1.0);
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;
        void main() {
            FragColor = vec4(1.0, 0.5, 0.2, 1.0); // orange
        }
    )";

    // 1. Compile vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);

    // 2. Compile fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);

    // 3. Link shaders into program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // 4. Set up vertex data
    float vertices[] = {
         0.0f,  0.5f, 0.0f,  // Top
        -0.5f, -0.5f, 0.0f,  // Bottom-left
         0.5f, -0.5f, 0.0f   // Bottom-right
    };

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 5. Draw
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Optional: cleanup if drawing only once
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram); 

}

void ClusterGLCaller::prepareDrawDebugQuad(){

    quadCircleData = Circle(150.0f, false); 
    std::vector<float> quadVertices;

    // struct Point loc = {0.0, 0.0, 0.0};
    // this->outerCircleData.setLocation(loc);
    quadCircleData.createCircle(quadVertices, 75.0f);
    this->quadCircleComp = Component(quadVertices);

    quadCircleComp.setVertexAttribPointer(0, 3, 5, 0);
	quadCircleComp.setVertexAttribPointer(1, 2, 5, (void*)(3 * sizeof(float)));
    quadCircleComp.setShader(this->quadDebugShader);

}

void ClusterGLCaller::drawDebugQuad(){

    unsigned int projectionLoc        = quadCircleComp.getUniformLocation((char*)"projection");
    unsigned int isOuterCircle        = quadCircleComp.getUniformLocation((char*)"isOuterCircle");
    unsigned int isGlowCircleLocation = quadCircleComp.getUniformLocation((char*)"isGlowCircle");
    unsigned int isGlowWhite          = quadCircleComp.getUniformLocation((char*)"isGlowWhite");
    unsigned int moveTransformLoc     = quadCircleComp.getUniformLocation((char*)"transform");
    unsigned int outColorLoc          = quadCircleComp.getUniformLocation((char*)"outColor");
    unsigned int isInsideOut          = quadCircleComp.getUniformLocation((char*)"isInsideOut");

    quadCircleComp.useShader();
    this->quadCircleComp.bindVertexArray();
    this->quadCircleComp.setUniformMatrix4fv(projectionLoc, this->orthoProjectionMatrix);
    this->quadCircleComp.setUniform1f(isOuterCircle, true);
    this->quadCircleComp.setUniform1f(isOuterCircle, 1.0f);
    glm::mat4 debugTransform = glm::mat4(1.0f);
    debugTransform = glm::translate(debugTransform, this->moveToHalfVec);
    this->quadCircleComp.setUniformMatrix4fv(moveTransformLoc, debugTransform);
    this->quadCircleComp.setUniform1f(isGlowCircleLocation, false);
    this->quadCircleComp.draw(3*2*360);
    // These two lines draw the inner circle for the needle!
    /*
    this->quadCircleComp.setUniform4f(outColorLoc, glm::vec4(1.0f, 1.0f, 1.0f, 0.3f));
    this->quadCircleComp.setUniform1f(isGlowCircleLocation, true);
    this->quadCircleComp.setUniform1f(isInsideOut, false);
    this->quadCircleComp.setUniformMatrix4fv(moveTransformLoc, this->speedometerInnerCircleTransform);
    this->quadCircleComp.draw(6*3*359);
    this->quadCircleComp.setUniform4f(outColorLoc, glm::vec4(0.0f));
    this->quadCircleComp.setUniform1f(isInsideOut, true);
    */
}

void ClusterGLCaller::draw(float i){
    
    glClearColor(0.10, 0.10, 0.10, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
    //glEnable(GL_POINT_SMOOTH);   
    //glEnable(GL_MULTISAMPLE);

    //this->drawDebugQuad();
    drawRMPComponent();
    drawSpeedometerComponent(0.0f);
    drawSpeedometerNeedle(1.0f);
    drawRpmNeedle(30.0f);
    drawRpmNumbers();
    drawSpeedometerNumbers();
};