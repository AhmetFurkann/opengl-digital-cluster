#ifndef DEBUG_DRAWER_H
#define DEBUG_DRAWER_H

#include "component.h"
#include "shader_program.h"

class DebugDrawer
{
private:
    Component debugPoint;
    
    void prepareDebugComponent();
    void prepareDebugShader();
    void updateDebugPoint(std::vector<float> newData, unsigned int offset);

    // Shaders 
    std::string debugPointShaderKey;
    ShaderProgram *debugPointShader;
    // Point Debugger GLSL Variables
    unsigned int debugPointProjectionLoc;
    unsigned int debugPointTransform;

public:
    DebugDrawer();

    void drawDebugPoint(std::vector<float> newData,
                        unsigned int offset,
                        glm::mat4 projection,
                        glm::mat4 transform
                        );
};

#endif