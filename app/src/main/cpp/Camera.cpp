#include "Camera.h"


Camera::Camera(float fov, float zPosition, float nearDistance, float farDistance) {
    this->fov = fov;
    this->nearDistance = nearDistance;
    this->farDistance = farDistance;

    this->cameraPosition = glm::vec3(0, 0, zPosition);
    this->cameraCenter = glm::vec3(0, 0, 0);

    viewMatrix = glm::lookAt(cameraPosition,
                                       cameraCenter,
                                       glm::vec3(0, 1, 0));
    jitterPos = 0;


}

void Camera::setScreenSize(unsigned width, unsigned height) {
    this->width = width;
    this->height = height;
    aspectRatio = float(width)/ height;
    projectionMatrix = glm::perspective(glm::radians(fov),
                                               aspectRatio,
                                               nearDistance,
                                               farDistance);

    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

glm::mat4 Camera::getViewProjectionMatrix() {
    return viewProjectionMatrix;
}

glm::vec3 Camera::getPosition() {
    return rotationY * cameraPosition;

}

glm::mat4 Camera::getViewMatrix() {
    return viewMatrix;
}

glm::mat4 Camera::getProjectionMatrix() {
    return projectionMatrix;
}

glm::mat4 Camera::jitter() {
    glm::vec2 jitter = jitters[jitterPos % 2];
    jitter.x /= width;
    jitter.y /= height;
    glm::mat4 pMCopy = projectionMatrix;
    pMCopy[2][0] += jitter.x;
    pMCopy[2][1] += jitter.y;
    return pMCopy;
}

void Camera::setRotationY(glm::mat4 matrix) {
    rotationY = matrix;
    glm::vec3 newPosition = glm::mat3(matrix) * cameraPosition;
    viewMatrix = glm::lookAt(newPosition, cameraCenter, glm::vec3(0,1,0));
}

unsigned int Camera::getJitterPosition() {
    return jitterPos;
}

void Camera::incJitterPosition(){
    jitterPos++;
}