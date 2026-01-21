#include <algorithm>

#include "buffer_manager.h"
#include "gl_header_wrapper.h"

void BufferManager::createBuffer(std::vector<float> bufferData){
    // TODO: In order not to overwrite the VAO member that belongs to the object/instance 
    float verticesArray[bufferData.size()];
    std::copy(bufferData.begin(), bufferData.end(), verticesArray);

    glGenBuffers(1, &this->buffer);
    glGenVertexArrays(1, &this->VAO);

    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesArray), verticesArray, GL_STATIC_DRAW);
};

void BufferManager::addVertexAttribPointer(int index, int numberOfComponents, int byteOffset, void *pointer){
    glVertexAttribPointer(index, numberOfComponents, GL_FLOAT, GL_FALSE, sizeof(float) * byteOffset, pointer);
	glEnableVertexAttribArray(index);
};

// void BufferManager::addTexture(int index, int size, int offset, int potiner){
//
// };

void BufferManager::updateBuffer(std::vector<float> bufferData, unsigned int offset){
    float verticesArray[bufferData.size()];
    std::copy(bufferData.begin(), bufferData.end(), verticesArray);
    glBindBuffer(GL_ARRAY_BUFFER, this->buffer);
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(float) * offset, sizeof(verticesArray), verticesArray);
}

void BufferManager::bindVertexArray(){
	glBindVertexArray(this->VAO);
};
