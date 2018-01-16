#ifndef NDK_OPENGL3_RENDERER_H
#define NDK_OPENGL3_RENDERER_H

#include <jni.h>
#include <string>
#include <stdlib.h>
#include <math.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/transform.hpp"

#include "utils/opengl.h"
#include "utils/logger.h"
#include "utils/myJNIHelper.h"
#include "utils/myShader.h"

#include "utils/tiny_obj_loader.h"
#include "utils/stb_image.h"


#include "Camera.h"
#include "FrameBuffer.h"

struct RendererOptions {
    unsigned int aaTechnique;
    std::string model;
    bool movingCamera;
};

struct Vertex {
    GLfloat vertex[3];
    GLfloat normal[3];
    GLfloat textureCoordinate[2];
};

struct SceneNode {
    int material_id;
    unsigned int vertexDataSize;
    Vertex *vertexData;
    GLuint startPosition;
    GLuint endPosition;
    GLuint diffuseTextureId;
    GLuint specularTextureId;
};

class Renderer {
public:
    Renderer(RendererOptions);

    virtual ~Renderer();

    void resize(int w, int h);

    bool init();

    void render();

private:

    void createBuffers(tinyobj::attrib_t param);
    void addTexture(std::string textureName, GLuint *textureId);
    void setMaterial(tinyobj::material_t &param, SceneNode &node);
    tinyobj::material_t getDefaultMaterial();
    void drawScene();

    const EGLContext mEglContext;
    glm::vec4 background;

    //Obj loading
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

    bool movingCamera;
    Camera *camera;
    glm::vec3 lightPos;
    FrameBuffer *frameBuffer;
    Shader *screenShader;
    Shader *phongShader;

    int width;
    int height;
    unsigned aaTechnique;
    std::string shader;
    std::string model;
    int64_t last_frame_ns;

    std::vector<SceneNode> sceneNodes;
    std::vector<GLuint> indices;

    GLuint sceneVAO;
    GLuint sceneVBO;
    GLuint quadVAO;
    GLuint quadVBO;
    GLuint ibo;


    glm::mat4 cageMatrix
            = translate(glm::vec3(-0.0f, -0.0f, -0.0f)) *
              rotate(glm::radians(0.0f), glm::vec3(1, 0, 0)) *
              rotate(glm::radians(35.0f), glm::vec3(0, 1, 0)) *
              scale(glm::vec3(.04f, .04f, .04f));

    glm::mat4 bikeMatrix
            = glm::translate(glm::vec3(-0.0f, -1.0f, 0.0f)) *
              glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(2.2f, 2.2f, 2.2f));

    glm::mat4 hairBallMatrix
            = glm::translate(glm::vec3(-0.0f, -0.0f, 0.0f)) *
              glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(0.3f, 0.3f, 0.3f));

    glm::mat4 sponzaMatrix
            = glm::translate(glm::vec3(0.0f, -5.0f, 5.0f)) *
              glm::rotate(glm::radians(5.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(90.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(0.01f, 0.01f, 0.01f));

    glm::mat4 dabrovicMatrix
            = glm::translate(glm::vec3(0.0f, -5.0f, 5.0f)) *
              glm::rotate(glm::radians(5.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(90.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(0.01f, 0.01f, 0.01f));

    float current_animation_angle;


};

extern Renderer *createRenderer(RendererOptions);

#endif //NDK_OPENGL3_RENDERER_H
