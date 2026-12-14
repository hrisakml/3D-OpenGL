#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

enum Camera_Movement {
    FOWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class Camera{
public:
    glm::vec3 cameraPos     = glm::vec3(0.0f, 0.0f, 0.3f);
    glm::vec3 cameraFront   = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 cameraUp      = glm::vec3(0.0f, 1.0f, 0.0f);

    float Yaw = -90.0f;
    float Pitch = 0.0f;
    float Sensitivity = 0.15f;
    float cameraSpeed;

    const int SPEED = 7;

    Camera();

    void processKeyboard(Camera_Movement direction, float deltaTime);
    void processMovement(float xOffset, float yOffset);
    void updateCameraVectors();
};

#endif