#ifndef BUFFER_MANAGER_H
#define BUFFER_MANAGER_H

#include <vector>

class BufferManager{
public:
    void createBuffer(std::vector<float> bufferData);
    void updateBuffer(std::vector<float> newData, unsigned int offset);
    void addVertexAttribPointer(int index, int size, int offset, void *pointer);
    // void addTexture(int index, int size, int offset, int potiner);
    void bindVertexArray();

private:
    std::vector<float> bufferData;
    unsigned int buffer;
    unsigned int VAO;
};
#endif