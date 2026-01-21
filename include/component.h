#ifndef COMPONENT_H
#define COMPONENT_H

#include <vector>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

#include "buffer_manager.h"

class Component{
public:
    explicit Component(std::vector<float> bufferData);
    explicit Component();
    unsigned int getShader();
    unsigned int getUniformLocation(char* uniformName);

    void setShader(unsigned int shader);
    void useShader();
    void bindVertexArray();

    void setBuffer(std::vector<float> bufferData);
    void setUniform1f(unsigned int location, bool value);
    void setUniform1f(unsigned int location, float value);
    void setUniform3f(unsigned int location, glm::vec3);
    void setUniform4f(unsigned int location, glm::vec4);
    void setUniformMatrix4fv(unsigned int location, glm::mat4 value);
    void setVertexAttribPointer(int index, int numberOfComponents, int byteOffset, void *pointer);

    void updateComponent(std::vector<float> newData, unsigned int offset);
    void draw(int count);
    void drawPoint(int count);

private:
    unsigned int shader;
    BufferManager bufferManager;
};
#endif