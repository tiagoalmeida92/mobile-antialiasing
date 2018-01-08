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
#include "Camera.h"
#include "FrameBuffer.h"

struct SceneNode;
struct MaterialVertices;
struct Vertex;

class Renderer {
public:
    Renderer(unsigned int aaTechnique, std::string string);
    virtual ~Renderer();
    void resize(int w, int h);
    bool init();
    void render();

private:

    void createBuffers(tinyobj::attrib_t param);
    void setMaterial(tinyobj::material_t &param);
    void drawScene();

    const EGLContext mEglContext;
    glm::vec4 background;

    //Obj loading
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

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

    std::vector<SceneNode> sceneNodes;
    std::vector<GLuint> indices;

    GLuint sceneVAO;
    GLuint sceneVBO;
    GLuint quadVAO;
    GLuint quadVBO;
    GLuint ibo;


    glm::mat4 bikeMatrix;
    glm::mat4 cageMatrix;
    glm::mat4 sponzaMatrix;

};

struct SceneNode {
    int material_id;
    unsigned int vertexDataSize;
    Vertex *vertexData;
    GLuint startPosition;
    GLuint endPosition;
};

struct Vertex {
    GLfloat vertex[3];
    GLfloat normal[3];
    GLfloat textureCoordinate[2];
};

extern Renderer *createRenderer(unsigned aaTechnique, std::string model);

#endif //NDK_OPENGL3_RENDERER_H
