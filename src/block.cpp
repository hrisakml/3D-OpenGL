#include "block.h"

Block::Block(){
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

    cubePositions = {
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };
}

void Block::render(float timeValue, const Camera &camera, const Shader &shaders, unsigned int WIDTH, unsigned int HEIGHT){
    if (!firstLoad){
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, posX));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texGridX));
        glEnableVertexAttribArray(2);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
        triangles = indices.size();

        firstLoad = true;
    }
    else
    {
        glBindVertexArray(VAO);
        model = glm::rotate(model, timeValue * glm::radians(50.0f), glm::vec3(1.0f, 1.0f, 0.0f));
        view = glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, camera.cameraUp);
        projection = glm::perspective(glm::radians(45.0f), (float)WIDTH/(float)HEIGHT, 0.1f, 100.0f);
        shaders.setMat4("view", view);
        shaders.setMat4("projection", projection);

        for (unsigned int i = 0; i < 10; i++)
        {
            model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            model = glm::rotate(model, timeValue * glm::radians(50.0f), glm::vec3(float(i+1), float(i), 0.0f));
            shaders.setMat4("model", model);
            glDrawElements(GL_TRIANGLES, triangles, GL_UNSIGNED_INT, 0);
        }
    }
}