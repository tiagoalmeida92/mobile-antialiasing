#ifndef NDKTEST_GLES3JNI_H
#define NDKTEST_GLES3JNI_H

static const int VERTEX_INDEX = 0;
static const int NORMAL_INDEX = 1;

#include <jni.h>
#include <string>
#include <stdlib.h>
#include <math.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/transform.hpp"
#include "glm/gtc/type_ptr.inl"


#include "utils/opengl.h"
#include "utils/logger.h"
#include "utils/myJNIHelper.h"
#include "utils/tiny_obj_loader.h"
#include "utils/myShader.h"
#include "Camera.h"


class Renderer {
public:
    virtual ~Renderer();
    void resize(int w, int h);
    bool init();
    void render();
    Renderer();

private:

    const EGLContext mEglContext;
    GLuint mProgram;

    //Buffers
    GLuint vertexBuffer;
    GLuint index_buffer;
    GLuint normalBuffer;

    //Obj loading
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

    Camera* camera;

    void createBuffers(tinyobj::attrib_t param);

    unsigned int numTriangles;
};

extern Renderer *createRenderer();
extern MyJNIHelper* jniHelper;


#endif //NDKTEST_GLES3JNI_H
