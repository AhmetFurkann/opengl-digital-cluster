#ifndef APPLICATION_H
#define APPLICATION_H

#include "glfw_window_utils.h"
#include "cluster_GL_caller.h"

class Application{
private:
    float windowWidth, windowHeight;
    ClusterGLCaller* clusterGLCaller;
    GLFWwindow *window;

    void glStart();
    int prepareWindow();

public:
    Application(float, float);
    void render();
    void run();
};
#endif
