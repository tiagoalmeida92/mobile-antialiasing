#define TINYOBJLOADER_IMPLEMENTATION // define this in only *one* .cc

#include "gles3jni.h"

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
                            glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
                            glm::scale(glm::vec3(1.5f, 1.5f, 1.5f));

    GLint location = glGetUniformLocation(mProgram, "Model"); //TODO
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    GLint uniformLocation = glGetUniformLocation(mProgram, "VP"); //TODO
    glUniformMatrix4fv(uniformLocation, 1, GL_FALSE,
                       glm::value_ptr(camera->getViewProjectionMatrix()));

    //TODO
    glDrawArrays(GL_TRIANGLES, 0, numTriangles);
//    int index_buffer_size = 0;
//    for (size_t i = 0; i < shapes.size(); i++) {
//        glDrawElements(GL_TRIANGLES, (GLsizei) shapes[i].mesh.indices.size(), GL_UNSIGNED_INT,
//                       (void *) index_buffer_size);
//        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
//    }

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
    if (isMtlFilePresent) {
        mtlFile = mtlFile.substr(0, mtlFile.find_last_of("\\/") + 1);
    }
    tinyobj::attrib_t attrib;

    std::string err;
    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, objFile.c_str(),
                                mtlFile.c_str());
    if (!err.empty()) { // `err` may contain warning message.
        LOGD("%s", err.c_str());
    }
    if (!ret) {
        exit(1);
    }

    createBuffers(attrib);

    //Make room for vertices and normals
/*    float *vb = (float *) malloc(sizeof(float) * attrib.vertices.size() * 2);
//
//
//    //Buffer (VVVV NNNN) approach
//    for (int i = 0; i < shapes.size(); i += 3) {
//        shapes[i].mesh.indices[0].vertex_index
//        vb[i] = attrib.vertices[i];
//        vb[i + 1] = attrib.vertices[i + 1];
//        vb[i + 2] = attrib.vertices[i + 2];
//    }

//    glGenBuffers(1, &vertexBuffer);
//    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
//    glBufferData(GL_ARRAY_BUFFER, attrib.vertices.size() * sizeof(tinyobj::real_t),
//                 &attrib.vertices[0], GL_STATIC_DRAW);
//
//    glEnableVertexAttribArray(VERTEX_INDEX);
//    glVertexAttribPointer(VERTEX_INDEX, 3, GL_FLOAT, GL_FALSE, 0, (void *) 0);

    //Create indices buffer
//    glGenBuffers(1, &index_buffer);
//    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
//    int index_buffer_size = 0;
//    for (size_t i = 0; i < shapes.size(); i++) {
//        index_buffer_size += sizeof(unsigned int) * shapes[i].mesh.indices.size();
//
//    }
//    glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_size, NULL, GL_STATIC_DRAW);
//    index_buffer_size = 0;
//    for (size_t i = 0; i < shapes.size(); i++) {
//        std::vector<int> vertexIndices;
//        std::vector<tinyobj::index_t> indices = shapes[i].mesh.indices;
//        for (int j = 0; j < indices.size(); ++j) {
//            vertexIndices.push_back(indices[j].vertex_index);
//
//            //TODO
//
//
//        }
//        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * vertexIndices.size(),
//                        &vertexIndices[0]);
//        index_buffer_size += sizeof(unsigned int) * indices.size();
//    }

    //Create normal buffer
//    glGenBuffers(1, &normalBuffer);
//    glBindBuffer(GL_ARRAY_BUFFER, normalBuffer);
//    glBufferData(GL_ARRAY_BUFFER, attrib.normals.size() * sizeof(tinyobj::real_t),
//                 &attrib.normals[0], GL_STATIC_DRAW);
//
//    glEnableVertexAttribArray(NORMAL_INDEX);
*/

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

void Renderer::createBuffers(tinyobj::attrib_t attrib) {

    LOGD("%d shapes", shapes.size());

    std::vector<float> buffer; //TODO float[] more performance
    // Loop over shapes
    for (size_t s = 0; s < shapes.size(); s++) {
        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            int fv = shapes[s].mesh.num_face_vertices[f];

            // Loop over vertices in the face.
            for (size_t v = 0; v < fv; v++) {
                // access to vertex
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                tinyobj::real_t vx = attrib.vertices[3 * idx.vertex_index + 0];
                tinyobj::real_t vy = attrib.vertices[3 * idx.vertex_index + 1];
                tinyobj::real_t vz = attrib.vertices[3 * idx.vertex_index + 2];
                tinyobj::real_t nx = attrib.normals[3 * idx.normal_index + 0];
                tinyobj::real_t ny = attrib.normals[3 * idx.normal_index + 1];
                tinyobj::real_t nz = attrib.normals[3 * idx.normal_index + 2];
                buffer.push_back(vx); buffer.push_back(vy); buffer.push_back(vz);
                buffer.push_back(nx); buffer.push_back(ny); buffer.push_back(nz);
            }

            index_offset += fv;

            // per-face material
            shapes[s].mesh.material_ids[f];
        }
    }

    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, buffer.size() * sizeof(float),
                 &buffer[0], GL_STATIC_DRAW);

    glVertexAttribPointer(VERTEX_INDEX, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(VERTEX_INDEX);
    // normal attribute
    glVertexAttribPointer(NORMAL_INDEX, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(NORMAL_INDEX);


    numTriangles = buffer.size() / 6;
    LOGD("%d triangles", numTriangles);

}
