#ifndef NDKTEST_CAMERA_H
#define NDKTEST_CAMERA_H


#include "glm/vec3.hpp"
#include "glm/gtc/matrix_transform.hpp"

class Camera {
public:
    Camera(float fov = 45,
           float zPosition = 5,
           float nearDistance = 1,
           float farDistance = 1000);

    void setPosition(glm::vec3 position);
    void setAspectRatio(float value);
    glm::mat4 getViewProjectionMatrix();
    glm::vec3 getPosition();

    glm::mat4 getViewMatrix();

    glm::mat4 getProjectionMatrix();

    void setRotationY(glm::mat3 matrix);

private:
    float fov;
    float nearDistance, farDistance;
    float aspectRatio;

    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::mat4 viewProjectionMatrix;
    glm::vec3 cameraPosition;

    glm::vec3 cameraCenter;
    glm::mat3 rotationY;
};


#endif //NDKTEST_CAMERA_H
