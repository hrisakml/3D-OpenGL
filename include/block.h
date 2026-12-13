#ifndef BLOCK_H
#define BLOCK_H

#include <vector>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"

struct Vertex
{
    float posX, posY, posZ;
    float texGridX, texGridY;
};

class Block{
public:
    Block();
    unsigned int VBO, VAO, EBO;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

#endif