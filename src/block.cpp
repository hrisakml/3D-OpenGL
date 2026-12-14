#include "block.h"
#include <iostream>

Block::Block(){
    stbi_set_flip_vertically_on_load(true);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    texture[0] = textures.genTexture("../assets/grassblock.png");
    texture[1] = textures.genTexture("../assets/light.png");

    vertices = {
        {-0.5f, -0.5f,  0.5f,  0.0f, 0.0f},
        { 0.5f, -0.5f,  0.5f,  1.0f, 0.0f},
        { 0.5f,  0.5f,  0.5f,  1.0f, 1.0f},
        {-0.5f,  0.5f,  0.5f,  0.0f, 1.0f},
        // back (z = -0.5)
        { 0.5f, -0.5f, -0.5f,  0.0f, 0.0f},
        {-0.5f, -0.5f, -0.5f,  1.0f, 0.0f},
        {-0.5f,  0.5f, -0.5f,  1.0f, 1.0f},
        { 0.5f,  0.5f, -0.5f,  0.0f, 1.0f},
        // left (x = -0.5)
        {-0.5f, -0.5f, -0.5f,  0.0f, 0.0f},
        {-0.5f, -0.5f,  0.5f,  1.0f, 0.0f},
        {-0.5f,  0.5f,  0.5f,  1.0f, 1.0f},
        {-0.5f,  0.5f, -0.5f,  0.0f, 1.0f},
        // right (x = +0.5)
        { 0.5f, -0.5f,  0.5f,  0.0f, 0.0f},
        { 0.5f, -0.5f, -0.5f,  1.0f, 0.0f},
        { 0.5f,  0.5f, -0.5f,  1.0f, 1.0f},
        { 0.5f,  0.5f,  0.5f,  0.0f, 1.0f},
        // top (y = +0.5)
        {-0.5f,  0.5f,  0.5f,  0.0f, 0.0f},
        { 0.5f,  0.5f,  0.5f,  1.0f, 0.0f},
        { 0.5f,  0.5f, -0.5f,  1.0f, 1.0f},
        {-0.5f,  0.5f, -0.5f,  0.0f, 1.0f},
        // bottom (y = -0.5)
        {-0.5f, -0.5f, -0.5f,  0.0f, 0.0f},
        { 0.5f, -0.5f, -0.5f,  1.0f, 0.0f},
        { 0.5f, -0.5f,  0.5f,  1.0f, 1.0f},
        {-0.5f, -0.5f,  0.5f,  0.0f, 1.0f},
    };

    for (int i=0; i<6; i++){
        unsigned int j = i*4;
        indices.insert(indices.end(), {j, j+1, j+2, j+2, j+3, j});
    }

    for (int i=0; i<CUBES; i++){
        int cType = rand()%(int)BlockType::COUNT;
        cubePositions.push_back(glm::vec3(getRandomFR(-DISTANCE, DISTANCE), getRandomFR(-DISTANCE, DISTANCE), getRandomFR(-DISTANCE, DISTANCE)));
        cubeTypes.push_back(static_cast<BlockType>(cType));
    }

    std::cout<<cubePositions.size()<<std::endl;
}

void Block::render(float timeValue, const Camera &camera, const Shader &shaders, unsigned int WIDTH, unsigned int HEIGHT){
    if (!firstLoad){
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        triangles = indices.size();

        firstLoad = true;
    }
    else
    {
        model = glm::rotate(model, timeValue * glm::radians(50.0f), glm::vec3(1.0f, 1.0f, 0.0f));
        view = glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, camera.cameraUp);
        projection = glm::perspective(glm::radians(45.0f), (float)WIDTH/(float)HEIGHT, 0.1f, 100.0f);
        shaders.setMat4("view", view);
        shaders.setMat4("projection", projection);

        for (unsigned int i = 0; i < cubePositions.size(); i++)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture[(int)cubeTypes[i]]);

            model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            model = glm::rotate(model, timeValue * glm::radians(50.0f), glm::vec3(float(i+1), float(i), 0.0f));
            shaders.setMat4("model", model);

            buildMesh(cubeTypes[i]);
            glBindVertexArray(VAO[(int)cubeTypes[i]]);
            glDrawElements(GL_TRIANGLES, triangles, GL_UNSIGNED_INT, 0);
        }
    }
}

void Block::setFaceCell(std::vector<Vertex> &v, int face, int col, int row, int cols, int rows){
    float w = 1.0f / cols;
    float h = 1.0f / rows;

    float left = col * w;
    float right = (col + 1) * w;
    float bottom = row * h;
    float top = (row + 1) * h;

    v[face * 4 + 0].texGridX = left;
    v[face * 4 + 1].texGridX = right;
    v[face * 4 + 2].texGridX = right;
    v[face * 4 + 3].texGridX = left;

    v[face * 4 + 0].texGridY = bottom;
    v[face * 4 + 1].texGridY = bottom;
    v[face * 4 + 2].texGridY = top;
    v[face * 4 + 3].texGridY = top;
}

void Block::buildMesh(BlockType type)
{
    int t = (int)type;
    const BlockInfo &info = blockInfo[t];

    std::vector<Vertex> v = vertices;
    setFaceCell(v, 4, info.top.col, info.top.row, info.COLS, info.ROWS);
    setFaceCell(v, 5, info.bottom.col, info.bottom.row, info.COLS, info.ROWS);
    for (int i=0; i<4; i++)
        setFaceCell(v, i, info.side.col, info.side.row, info.COLS, info.ROWS);

    glGenVertexArrays(1, &VAO[t]);
    glGenBuffers(1, &VBO[t]);
    glBindVertexArray(VAO[t]);

    glBindBuffer(GL_ARRAY_BUFFER, VBO[t]);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, posX));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texGridX));
    glEnableVertexAttribArray(2);
}

float Block::getRandomFR(int min, int max){
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(min, max);
    return distr(gen);
}