#ifndef BLOCK_H
#define BLOCK_H

#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "camera.h"
#include "shader.h"

class Block{
public:
    struct Vertex
    {
        float posX, posY, posZ;
        float texGridX, texGridY;
    };

    Block();

    void render(float timeValue, const Camera &camera, const Shader &shaders, unsigned int WIDTH, unsigned int HEIGHT);

    unsigned int VBO, VAO, EBO;
    bool firstLoad = false;
    unsigned int triangles;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<glm::vec3> cubePositions;

    glm::mat4 model         = glm::mat4(1.0f);
    glm::mat4 view          = glm::mat4(1.0f);
    glm::mat4 projection    = glm::mat4(1.0f);
};

#endif