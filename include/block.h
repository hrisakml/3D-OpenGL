#ifndef BLOCK_H
#define BLOCK_H

#include <vector>
#include <random>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "camera.h"
#include "shader.h"
#include "texture.h"

class Block{
public:
    struct Vertex
    {
        float posX, posY, posZ;
        float texGridX, texGridY;
    };

    enum class BlockType{
        Grass,
        Light,
        COUNT
    };

    struct Cell{ int col, row; };

    struct BlockInfo
    {
        Cell top, side, bottom;
        int COLS, ROWS;
    };

    BlockInfo blockInfo[(int)BlockType::COUNT] = {
        // Top  Bottom   Side
        { {1,0}, {0,0}, {0,1}, 2, 2 },        // Grass
        { {0,0}, {0,0}, {0,0}, 1, 1 }         // Lantern
    };

    Block();

    void render(float timeValue, const Camera &camera, const Shader &shaders, unsigned int WIDTH, unsigned int HEIGHT);
    float getRandomFR(int min, int max);
    void setFaceCell(std::vector<Vertex> &v, int face, int col, int row, int cols, int rows);
    void buildMesh(BlockType type);

    unsigned int VBO[(int)BlockType::COUNT], 
                VAO[(int)BlockType::COUNT], 
                EBO;
    bool firstLoad = false;
    unsigned int triangles;
    const unsigned int CUBES = 50;
    const unsigned int DISTANCE = 10;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<glm::vec3> cubePositions;
    std::vector<BlockType> cubeTypes;

    Texture textures;
    unsigned int texture[3];

    glm::mat4 model         = glm::mat4(1.0f);
    glm::mat4 view          = glm::mat4(1.0f);
    glm::mat4 projection    = glm::mat4(1.0f);
};

#endif