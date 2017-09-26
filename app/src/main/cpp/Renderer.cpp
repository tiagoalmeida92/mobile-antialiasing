#define TINYOBJLOADER_IMPLEMENTATION // define this in only *one* .cc

#include "gles3jni.h"
#include "utils/myShader.h"

static const char VERTEX_SHADER[] =
        "#version 300 es\n"
                "layout(location = 0) in vec4 in_Position;\n"
                "layout(location = 4) uniform mat4 MVP;\n"
                "void main(void){\n"
                "    gl_Position = MVP * in_Position;\n"
                "}\n";

static const char FRAGMENT_SHADER[] =
        "#version 300 es\n"
                "out vec4 out_Color;\n"
                "void main(void){\n"
                "   out_Color = vec4(1,0,0,1);\n"
                "}\n";


Renderer::Renderer()
        : mEglContext(eglGetCurrentContext()),
          mProgram(0) {

    camera = new Camera();
}

Renderer *createRenderer() {
    Renderer *renderer = new Renderer;
    if (!renderer->init()) {
        delete renderer;
        return NULL;
    }
    return renderer;
}

void Renderer::render() {
    glClearColor(0.2f, 0.2f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(mProgram);

    glUniformMatrix4fv(4, 1, GL_FALSE, glm::value_ptr(camera->getViewProjectionMatrix()));

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void *) 0);

    int index_buffer_size = 0;
    for (size_t i = 0; i < shapes.size(); i++) {
        glDrawElements(GL_TRIANGLES, (GLsizei) shapes[i].mesh.indices.size(), GL_UNSIGNED_INT,
                       (void *) index_buffer_size);
        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
    }

    glDisableVertexAttribArray(0);

    glUseProgram(0);


    checkGlError("Renderer::render");
}

bool Renderer::init() {

    std::string objFile = "meshes/cube.obj";
    bool isFilePresent = gHelperObject->ExtractAssetReturnFilename(objFile, objFile);

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::material_t> materials;


    std::string err;
    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, objFile.c_str());

    if (!err.empty()) { // `err` may contain warning message.
        LOGE("%s", err.c_str());
    }

    if (!ret) {
        exit(1);
    }

    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, attrib.vertices.size() * sizeof(tinyobj::real_t),
                 &attrib.vertices[0], GL_STATIC_DRAW);

    glGenBuffers(1, &index_buffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);

    int index_buffer_size = 0;
    for (size_t i = 0; i < shapes.size(); i++) {
        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
    }
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_size, NULL, GL_STATIC_DRAW);
    index_buffer_size = 0;
    for (size_t i = 0; i < shapes.size(); i++) {
        std::vector<int> vertexIndices;
        for (auto indexObj : shapes[i].mesh.indices) {
            vertexIndices.push_back(indexObj.vertex_index);
        }
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * vertexIndices.size(),
                        &vertexIndices[0]);
        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
    }


    std::string vertexShader = "shaders/vertex.glsl";
    std::string fragmentShader = "shaders/fragment.glsl";

    mProgram = LoadShaders(vertexShader, fragmentShader);
    if (!mProgram)
        return false;

    return true;
}


Renderer::~Renderer() {
    /* The destructor may be called after the context has already been
     * destroyed, in which case our objects have already been destroyed.
     *
     * If the context exists, it must be current. This only happens when we're
     * cleaning up after a failed init().
     */


}

void Renderer::resize(int w, int h) {
    glViewport(0, 0, w, h);
    camera->setAspectRatio(((float) w / h));
}
