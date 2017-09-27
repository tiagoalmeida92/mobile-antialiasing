#define TINYOBJLOADER_IMPLEMENTATION // define this in only *one* .cc

#include "gles3jni.h"
#include "utils/myShader.h"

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

    glm::mat4 modelMatrix = glm::rotate(glm::radians(30.0f), glm::vec3(1, 0, 0)) *
            glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) * glm::scale(glm::vec3(2.0f, 2.0f, 2.0f));

    GLint location = glGetUniformLocation(mProgram, "Model"); //TODO
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    GLint uniformLocation = glGetUniformLocation(mProgram, "VP"); //TODO
    glUniformMatrix4fv(uniformLocation, 1, GL_FALSE, glm::value_ptr(camera->getViewProjectionMatrix()));

    int index_buffer_size = 0;
    for (size_t i = 0; i < shapes.size(); i++) {
        glDrawElements(GL_TRIANGLES, (GLsizei) shapes[i].mesh.indices.size(), GL_UNSIGNED_INT,
                       (void *) index_buffer_size);
        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
    }

    glUseProgram(0);

    checkGlError("Renderer::render");
}

bool Renderer::init() {

    // Enable depth test
    glEnable(GL_DEPTH_TEST);
    // Accept fragment if it closer to the camera than the former one
    glDepthFunc(GL_LESS);

    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);

    std::string objFile = "meshes/cube.obj";
    std::string mtlFile = "meshes/cube.mtl";
    bool isFilePresent = gHelperObject->ExtractAssetReturnFilename(objFile, objFile);
    bool isMtlFilePresent = gHelperObject->ExtractAssetReturnFilename(mtlFile, mtlFile);
    if(isMtlFilePresent){
        mtlFile = mtlFile.substr(0, mtlFile.find_last_of("\\/") + 1);
    }
    tinyobj::attrib_t attrib;

    std::string err;
    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, objFile.c_str(), mtlFile.c_str());
    if (!err.empty()) { // `err` may contain warning message.
        LOGD("%s", err.c_str());
    }
    if (!ret) {
        exit(1);
    }

    //Create vertex buffer
    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, attrib.vertices.size() * sizeof(tinyobj::real_t),
                 &attrib.vertices[0], GL_STATIC_DRAW);

    glEnableVertexAttribArray(VERTEX_INDEX);
    glVertexAttribPointer(VERTEX_INDEX, 3, GL_FLOAT, GL_FALSE, 0, (void *) 0);

    //Create indices buffer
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
        std::vector<tinyobj::index_t> indices = shapes[i].mesh.indices;
        for (int j = 0; j < indices.size(); ++j) {
            vertexIndices.push_back(indices[j].vertex_index);
        }
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * vertexIndices.size(),
                        &vertexIndices[0]);
        index_buffer_size += sizeof(unsigned int) * indices.size();
    }

    //Create normal buffer
    glGenBuffers(1, &normalBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, normalBuffer);
    glBufferData(GL_ARRAY_BUFFER, attrib.normals.size() * sizeof(tinyobj::real_t),
                 &attrib.normals[0], GL_STATIC_DRAW);

    glEnableVertexAttribArray(NORMAL_INDEX);
    glVertexAttribPointer(NORMAL_INDEX, 3, GL_FLOAT, GL_FALSE, 0, (void *) 0);

    std::string vertexShader = "shaders/vertex.glsl";
    std::string fragmentShader = "shaders/fragment.glsl";

    mProgram = LoadShaders(vertexShader, fragmentShader);

    checkGlError("Renderer::init");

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

    //TODO

}

void Renderer::resize(int w, int h) {
    glViewport(0, 0, w, h);
    camera->setAspectRatio(((float) w / h));
}
