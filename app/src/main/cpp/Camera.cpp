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

void Camera::setAspectRatio(float value) {

    aspectRatio = value;
    glm::mat4 projectionMat = glm::perspective(fov * float(M_PI / 180),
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
