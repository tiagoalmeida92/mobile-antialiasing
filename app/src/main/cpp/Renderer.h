#ifndef NDK_OPENGL3_RENDERER_H
#define NDK_OPENGL3_RENDERER_H

static const int VERTEX_INDEX = 0;
static const int NORMAL_INDEX = 1;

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
#include "Camera.h"
#include "FrameBuffer.h"

struct MaterialVertices;

class Renderer {
public:
    virtual ~Renderer();
    void resize(int w, int h);
    bool init();
    void render();
    Renderer(unsigned int aaTechnique, std::string string);

private:

    const EGLContext mEglContext;

    glm::vec4 background;

    //Obj loading
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::vector<MaterialVertices> materialVertices;

    Camera* camera;

    void createBuffers(tinyobj::attrib_t param);

    unsigned int numTriangles;

    glm::vec3 lightPos;

    Shader* phongShader;

    void setMaterial(tinyobj::material_t &param);

    FrameBuffer *frameBuffer;
    Shader *screenShader;

    void drawScene();

    GLuint sceneVAO;
    GLuint sceneVBO;
    GLuint quadVAO;
    GLuint quadVBO;
    int width;
    int height;
    unsigned aaTechnique;
    std::string shader;
    std::string model;

    glm::mat4 cageMatrix
            = translate(glm::vec3(-1.0f, -1.0f, -5.0f)) *
              rotate(glm::radians(-90.0f), glm::vec3(1, 0, 0)) *
              rotate(glm::radians(35.0f), glm::vec3(0, 1, 0)) *
              scale(glm::vec3(.10f, .10f, .10f));

    glm::mat4 bikeMatrix
            =   glm::translate(glm::vec3(-0.5f, -1.0f, 0.0f)) *
                glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
                glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
                glm::scale(glm::vec3(2.2f, 2.2f, 2.2f));

    glm::mat4 sponzaMatrix
        =
            glm::translate(glm::vec3(-0.01f, -1.0f, 0.0f)) *
            glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
           //glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
           glm::scale(glm::vec3(0.1f, 0.1f, 0.1f));
};

struct MaterialVertices {
    int material_id;
    unsigned int num_vertices;
};

extern Renderer *createRenderer(unsigned aaTechnique, std::string model);

#endif //NDK_OPENGL3_RENDERER_H
