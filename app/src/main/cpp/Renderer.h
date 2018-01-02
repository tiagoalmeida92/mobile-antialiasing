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
#include "Supersampler.h"

struct MaterialVertices;

class Renderer {
public:
    virtual ~Renderer();
    void resize(int w, int h);
    bool init();
    void render();
    Renderer(unsigned aaTechnique);

private:

    const EGLContext mEglContext;

    glm::vec4 background;

    //Buffers
    GLuint vertexBuffer;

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

    Supersampler *antialiasing;
    Shader *screenShader;

    void draw();

    GLuint quadVAO;
    GLuint quadVBO;
    int width;
    int height;
    unsigned aaTechnique;
    std::string shader;
};

struct MaterialVertices {
    int material_id;
    unsigned int num_vertices;
};

extern Renderer *createRenderer(unsigned aaTechnique);

#endif //NDK_OPENGL3_RENDERER_H
