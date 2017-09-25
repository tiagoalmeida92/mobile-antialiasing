#ifndef NDKTEST_CAMERA_H
#define NDKTEST_CAMERA_H


#include "glm/vec3.hpp"
#include "glm/gtc/matrix_transform.hpp"

class Camera {
public:
    Camera(float fov = 45,
           float zPosition = 10,
           float nearDistance = 1,
           float farDistance = 1000);

    void setAspectRatio(float value);

    glm::mat4 getViewProjectionMatrix();

private:
    float fov;
    float nearDistance, farDistance;
    float aspectRatio;

    glm::mat4 viewMatrix;
    glm::mat4 viewProjectionMatrix;

};


#endif //NDKTEST_CAMERA_H
