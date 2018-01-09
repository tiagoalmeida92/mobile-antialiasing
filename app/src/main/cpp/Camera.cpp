#include "Camera.h"


Camera::Camera(float fov, float zPosition, float nearDistance, float farDistance) {
    this->fov = fov;
    this->nearDistance = nearDistance;
    this->farDistance = farDistance;

    this->cameraPosition = glm::vec3(0, 0, zPosition);

    viewMatrix = glm::lookAt(cameraPosition,
                                       glm::vec3(0, 0, 0),
                                       glm::vec3(0, 1, 0));


}

void Camera::setPosition(glm::vec3 position){
    this->cameraPosition = position;
    viewMatrix = glm::lookAt(cameraPosition,
                             glm::vec3(0, 0, 0),
                             glm::vec3(0, 1, 0));
    glm::mat4 projectionMat = glm::perspective(glm::radians(fov),
                                               aspectRatio,
                                               nearDistance,
                                               farDistance);

    viewProjectionMatrix = projectionMat * viewMatrix;
}

void Camera::setAspectRatio(float value) {

    aspectRatio = value;
    glm::mat4 projectionMat = glm::perspective(glm::radians(fov),
                                               aspectRatio,
                                               nearDistance,
                                               farDistance);

    viewProjectionMatrix = projectionMat * viewMatrix;
}

glm::mat4 Camera::getViewProjectionMatrix() {
    return viewProjectionMatrix;
}

glm::vec3 & Camera::getPosition() {
    return cameraPosition;

}
