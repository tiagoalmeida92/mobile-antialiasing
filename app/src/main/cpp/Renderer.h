#ifndef NDK_OPENGL3_RENDERER_H
#define NDK_OPENGL3_RENDERER_H

#include <jni.h>
#include <string>
#include <stdlib.h>
#include <math.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/matrix_transform_2d.hpp"
#include "glm/gtx/transform.hpp"

#include "utils/opengl.h"
#include "utils/logger.h"
#include "utils/myJNIHelper.h"
#include "utils/myShader.h"

#include "utils/tiny_obj_loader.h"
#include "utils/stb_image.h"


#include "Camera.h"
#include "FrameBuffer.h"
#include "SMAA.h"
class SMAA;

struct RendererOptions {
    unsigned int aaTechnique;
    unsigned int aaTechnique2;
    std::string model;
    bool movingCamera;
};

//#define HAIRBALL

struct Vertex {
    GLfloat vertex[3];
    GLfloat normal[3];
#ifndef HAIRBALL
    GLfloat textureCoordinate[2];
#endif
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

    void zoom(float d, float d1);

    glm::vec4 background;

    GLuint quadVAO;
    GLuint quadVBO;
    Shader *blitShader;

    void blitFbo(GLuint fboSrc, GLuint texSrc, GLuint fboDst);

private:
    std::string findShader(unsigned int technique);
    void createBuffers(tinyobj::attrib_t &param, std::vector<tinyobj::shape_t> &vector);
    void addTexture(std::string textureName, GLuint *textureId);
    void setMaterial(tinyobj::material_t &param, SceneNode &node);
    tinyobj::material_t getDefaultMaterial();
    void renderWithAATechnique(unsigned int technique, FrameBuffer *, FrameBuffer *, Shader *);
    void drawScene(bool jitter, bool generateVelocityVectors = false);

    const EGLContext mEglContext;

    std::vector<tinyobj::material_t> materials;
    std::map<std::string, GLuint> textureCache;

    bool movingCamera;
    Camera *camera;
    glm::vec3 lightPos;
    FrameBuffer *frameBuffer;
    FrameBuffer *frameBuffer2;
    FrameBuffer *aaResultFrameBuffer2;
    FrameBuffer *aaResultFrameBuffer;

    Shader *phongShader;
    Shader *aa1ScreenShader;
    Shader *aa2screenShader;

    unsigned zoomCenterX;
    unsigned zoomCenterY;
    unsigned zoomSize;

    int width;
    int height;
    unsigned aaTechnique;
    unsigned aaTechnique2;
    std::string shader;
    std::string shader2;
    std::string model;
    SMAA * smaa;


    float current_animation_angle;
    uint64_t last_frame_ms;
    long cycle_ms;

    std::vector<SceneNode> sceneNodes;
    std::vector<GLuint> indices;


    GLuint sceneVAO;
    GLuint sceneVBO;
    GLuint ibo;

    GLuint testTextureId;

    glm::mat4 cageMatrix =
            rotate(glm::radians(0.0f), glm::vec3(1, 0, 0)) *
            rotate(glm::radians(35.0f), glm::vec3(0, 1, 0)) *
            scale(glm::vec3(.025f));

    glm::mat4 bikeMatrix
            = glm::translate(glm::vec3(0.0f, -0.8f, 0.0f)) *
              //glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(1.55f));

    glm::mat4 cubeMatrix
            = glm::translate(glm::vec3(0.0f, -0.2f, 0.0f)) *
              glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
              glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
              glm::scale(glm::vec3(1.55f));

    glm::mat4 hairBallMatrix =
//            glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
            glm::rotate(glm::radians(180.0f), glm::vec3(0, 1, 0)) *
            glm::scale(glm::vec3(0.25f));

    glm::mat4 sponzaMatrix =
            glm::translate(glm::vec3(0.0f, -50.0f, 0.0f)) *
            glm::rotate(glm::radians(0.0f), glm::vec3(1, 0, 0)) *
            glm::rotate(glm::radians(90.0f), glm::vec3(0, 1, 0)) *
            glm::scale(glm::vec3(0.1f));


    glm::mat4 previousMVPMatrix;

    unsigned frame;
    glm::mat4 modelMatrix;

    void debugTexture(GLuint fboSrc, GLuint texSrc);

    FrameBuffer *defaultFrameBuffer;
};

extern Renderer *createRenderer(RendererOptions);

#endif //NDK_OPENGL3_RENDERER_H
