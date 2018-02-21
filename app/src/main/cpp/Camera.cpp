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


}

void Camera::setPosition(glm::vec3 position){
    this->cameraPosition = position;
    viewMatrix = glm::lookAt(cameraPosition,
                             glm::vec3(0, 0, 0),
                             glm::vec3(0, 1, 0));
    projectionMatrix = glm::perspective(glm::radians(fov),
                                               aspectRatio,
                                               nearDistance,
                                               farDistance);

    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::setAspectRatio(float value) {

    aspectRatio = value;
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
    return (rotationY * (cameraPosition - cameraCenter)) + cameraCenter;;

}

glm::mat4 Camera::getViewMatrix() {
    return viewMatrix;
}

glm::mat4 Camera::getProjectionMatrix() {
    return projectionMatrix;
}

void Camera::setRotationY(glm::mat3 matrix) {
    glm::vec3 newPosition = (matrix * (cameraPosition - cameraCenter)) + cameraCenter;
    viewMatrix = glm::lookAt(newPosition, cameraCenter, glm::vec3(0,1,0));
}
