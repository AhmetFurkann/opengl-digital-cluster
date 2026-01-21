#include "debug_drawer.h"

DebugDrawer::DebugDrawer(){
    debugPointShaderKey = "debug_point_shader";
    prepareDebugComponent();
    prepareDebugShader();
    debugPointProjectionLoc = debugPointShader->getUniformLocation((char*)"projection");
    debugPointTransform     = debugPointShader->getUniformLocation((char*)"transform");
}

void DebugDrawer::prepareDebugComponent(){
    std::vector<float> initialValues = {0.0f, 0.0f};
    debugPoint = Component(initialValues);
    debugPoint.setVertexAttribPointer(0, 2, 2, (void*)0);
};

void DebugDrawer::prepareDebugShader(){
    debugPointShader = new ShaderProgram(debugPointShaderKey);
};

void DebugDrawer::updateDebugPoint(std::vector<float> newData, unsigned int offset){
    debugPoint.updateComponent(newData, offset);
};

void DebugDrawer::drawDebugPoint(std::vector<float> newData,
                                 unsigned int offset,
                                 glm::mat4 projection,
                                 glm::mat4 transform){
    debugPointShader->useShader();
    debugPointShader->setUniformMatrix4fv(debugPointProjectionLoc, projection);
    // Scale ve tranform'u ayrı ayrı handle et!
    debugPointShader->setUniformMatrix4fv(debugPointTransform, transform);
    updateDebugPoint(newData, offset);
    debugPoint.drawPoint(1);
}