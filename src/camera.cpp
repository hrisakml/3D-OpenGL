#include "camera.h"

Camera::Camera(){

}

void Camera::processKeyboard(Camera_Movement direction, float deltaTime){
    cameraSpeed = SPEED * deltaTime;
    if (direction == FOWARD){
        cameraPos += cameraSpeed * cameraFront;
    }
    if (direction == BACKWARD){
        cameraPos -= cameraSpeed * cameraFront;
    }
    if (direction == RIGHT){
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
    if (direction == LEFT){
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
}

void Camera::processMovement(float xOffset, float yOffset){
    const float sensitivity = 0.15f;
    xOffset *= sensitivity;
    yOffset *= sensitivity;

    Yaw += xOffset;
    Pitch += yOffset;

    if (Pitch > 89.0f)
        Pitch = 89.0f;
    if (Pitch < -89.0f)
        Pitch = -89.0f;

    updateCameraVectors();
}

void Camera::updateCameraVectors(){
    glm::vec3 direction;
    direction.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    direction.y = sin(glm::radians(Pitch));
    direction.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    cameraFront = glm::normalize(direction);
}