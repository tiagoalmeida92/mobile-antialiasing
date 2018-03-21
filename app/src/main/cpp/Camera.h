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

    void setScreenSize(unsigned width, unsigned height);
    glm::mat4 getViewProjectionMatrix();
    glm::vec3 getPosition();

    glm::mat4 getViewMatrix();

    glm::mat4 getProjectionMatrix();

    void setRotationY(glm::mat4 matrix);

    glm::mat4 jitter();

    unsigned int getJitterPosition();

    void incJitterPosition();

private:
    float fov;
    float nearDistance, farDistance;
    float aspectRatio;
    unsigned int width;
    unsigned int height;

    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::mat4 viewProjectionMatrix;
    glm::vec3 cameraPosition;

    glm::vec3 cameraCenter;
    glm::mat3 rotationY;
    unsigned jitterPos;
    glm::vec2 jitters [2] = {glm::vec2(0.25f, -0.25f), glm::vec2(-0.25f, 0.25f)};


};


#endif //NDKTEST_CAMERA_H
