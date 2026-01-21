#include "glfw_window_utils.h"

float isHit = false;
float ang = 0;
float speedAng = 28.0f;

void processInput(GLFWwindow *window){
		if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
			glfwSetWindowShouldClose(window, true);
		}
		if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
			isHit = false;
			static float ang = 0;
			static float speedAng = 28.0f;
			//ang += -270.0f * 0.005;
		}
		if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
			ang += abs(-270.0f) * 0.005;
			speedAng += abs(-270.0f) * 0.005555556;
		}
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height){
		glViewport(0,0, width, height);
}
