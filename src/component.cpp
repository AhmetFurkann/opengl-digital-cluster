#include "component.h"
#include "gl_header_wrapper.h"

Component::Component(std::vector<float> bufferData){
    //std::vector<float> copyVector(bufferData);
    this->bufferManager.createBuffer(bufferData);
};

Component::Component(){
    //std::vector<float> copyVector(bufferData);
};

unsigned int Component::getShader(){
    return this->shader;
};

unsigned int Component::getUniformLocation(char* uniformName){
    return glGetUniformLocation(this->shader, uniformName);
};

void Component::setShader(unsigned int shader){
    this->shader = shader;
};

void Component::setUniform1f(unsigned int location, bool value){
    glUniform1f(location, value);
};

void Component::setUniform1f(unsigned int location, float value){
    glUniform1f(location, value);
};

void Component::setUniform3f(unsigned int location, glm::vec3 value){
    glUniform3fv(location, 1, glm::value_ptr(value));
};

void Component::setUniform4f(unsigned int location, glm::vec4 value){
    glUniform4fv(location, 1, glm::value_ptr(value));
};

void Component::setUniformMatrix4fv(unsigned int location, glm::mat4 value){
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
};

void Component::setVertexAttribPointer(int index, int numberOfComponents, int byteOffset, void *pointer){
    this->bufferManager.addVertexAttribPointer(index, numberOfComponents, byteOffset, pointer);
};

void Component::useShader(){
    glUseProgram(this->shader);
};

void Component::bindVertexArray(){
    this->bufferManager.bindVertexArray();
};

void Component::draw(int count){
    bufferManager.bindVertexArray();
	glDrawArrays(GL_TRIANGLES, 0, count);
};

void Component::drawPoint(int count){
    bufferManager.bindVertexArray();
    // Enable programmable point size
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_POINT_SMOOTH); 
    // Optional: Enable anti-aliased round points

    glDrawArrays(GL_POINTS, 0, count);
};

void Component::updateComponent(std::vector<float> newData, unsigned int offset){
    this->bufferManager.updateBuffer(newData, offset);
};
