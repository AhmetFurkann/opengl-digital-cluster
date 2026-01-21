#include "application.h"

Application::Application(float windowWidth, float windowHeight){
    this->windowWidth = windowWidth;
    this->windowHeight = windowHeight;
    this->glStart();
    this->prepareWindow();
    this->clusterGLCaller = new ClusterGLCaller(windowWidth, windowHeight);
};

void Application::glStart(){
    glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_SAMPLES, 8);
};

int Application::prepareWindow(){
    this->window = glfwCreateWindow(this->windowWidth, this->windowHeight, "Digital Cluster", NULL, NULL);
	if(this->window == NULL){
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

    glfwMakeContextCurrent(this->window);
    glViewport(0, 0, this->windowWidth, this->windowHeight);

    glfwSetFramebufferSizeCallback(this->window, framebuffer_size_callback);
    glEnable(GL_MULTISAMPLE);
    return 0;
};

void Application::render(){
    float i = 10.0f;

    // Cluster Render Loop
	while(!glfwWindowShouldClose(this->window)){
        processInput(window);

        int width, height, frame_width, frame_height;
        glfwGetFramebufferSize(window, &frame_width, &frame_height);

        this->clusterGLCaller->onWindowResize(frame_width, frame_height);
        this->clusterGLCaller->draw(i);
        
        glfwSwapBuffers(this->window);
        glfwPollEvents();
    }
	glfwTerminate();
};

void Application::run(){
    this->render();
};
