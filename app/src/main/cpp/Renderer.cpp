#define TINYOBJLOADER_IMPLEMENTATION // define this in only *one* .cc

#define NOAA 0
#define SSAA 1
#define MSAA 2
#define FXAA 3

#include "Renderer.h"

const std::string OBJ_FILE = "bike_poly";
const std::string SHADER = "fxaa";

Renderer::Renderer(unsigned aaTechnique)
        : mEglContext(eglGetCurrentContext()) {
    background = glm::vec4(0.2f, 0.2f, 0.3f, 1.0f);
    camera = new Camera(45, 5, 1.0f, 1000);
    lightPos = glm::vec3(0.5f, 0.0f, 2.0f);
    this->aaTechnique = aaTechnique;
    switch (aaTechnique){
        case SSAA:
            shader = "supersampling";
            break;
        case FXAA:
            shader = "fxaa";
            break;
        case MSAA:
        case NOAA:
            shader = "passthrough";
            break;
    }

    if(aaTechnique == SSAA){
        antialiasing = new Supersampler(4);
    }else {
        antialiasing = new Supersampler(1);
    }

}

Renderer *createRenderer(unsigned aaTechnique) {
    Renderer *renderer = new Renderer(aaTechnique);
    if (!renderer->init()) {
        delete renderer;
        return NULL;
    }
    return renderer;
}

void Renderer::render() {

//    LOGD("Render begin...");

    // first pass
    antialiasing->bind();

    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    glBindVertexArray(0); //default TODO we should create explicitly
    phongShader->use();

    draw();

    antialiasing->unbind();


    //Second pass
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);

    glBindVertexArray(quadVAO);
    screenShader->use();
    glActiveTexture(GL_TEXTURE0);
    screenShader->setFloat("aaSamples", antialiasing->getSamples());
    screenShader->setInt("screenTexture", 0);
    screenShader->setVec2("inverseScreenSize", glm::vec2(1 / (float)width, 1 / (float)height));
    glBindTexture(GL_TEXTURE_2D, antialiasing->getTextureId());

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glUseProgram(0);

    checkGlError("Renderer::render");

//    LOGD("Render end");
}

void Renderer::draw() {
//    glm::mat4 modelMatrix
//            = translate(glm::vec3(-1.0f, -1.0f, -5.0f)) *
//              rotate(glm::radians(-90.0f), glm::vec3(1, 0, 0)) *
//              rotate(glm::radians(35.0f), glm::vec3(0, 1, 0)) *
//              scale(glm::vec3(.10f, .10f, .10f));

    //bike modelmatrix
    glm::mat4 modelMatrix
            =   glm::translate(glm::vec3(-0.5f, -1.0f, 0.0f)) *
                glm::rotate(glm::radians(15.0f), glm::vec3(1, 0, 0)) *
                glm::rotate(glm::radians(65.0f), glm::vec3(0, 1, 0)) *
                glm::scale(glm::vec3(2.2f, 2.2f, 2.2f));

    phongShader->setMat4("Model", modelMatrix);
    phongShader->setMat3("NormalMatrix", transpose(inverse(modelMatrix)));
    phongShader->setMat4("VP", camera->getViewProjectionMatrix());
    phongShader->setVec3("viewPos", camera->getPosition());

    phongShader->setVec3("light.position", lightPos);
    phongShader->setVec3("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
    phongShader->setVec3("light.diffuse", glm::vec3(1.0f, 1.0f, 1.0f));
    phongShader->setVec3("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));

    int pos = 0;
    for (int i = 0; i < materialVertices.size(); ++i) {
        MaterialVertices mv = materialVertices[i];
        setMaterial(materials[mv.material_id]);

        glDrawArrays(GL_TRIANGLES, pos, mv.num_vertices);
        pos += mv.num_vertices;
    }
}

bool Renderer::init() {
    glEnable(GL_DEPTH_TEST); // Enable depth test
    glDepthFunc(GL_LESS); // Accept fragment if it closer to the camera than the former one
    glEnable(GL_CULL_FACE); // Cull triangles which normal is not towards the camera

    std::string objFile = "meshes/" + OBJ_FILE + ".obj";
    std::string mtlFile = "meshes/" + OBJ_FILE + ".mtl";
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
        LOGE("%s", err.c_str());
    }
    if (!ret) {
        exit(1);
    }

    createBuffers(attrib);

    std::string vertexShader = "shaders/vertex.glsl";
    std::string fragmentShader = "shaders/phong.glsl";

    phongShader = new Shader(vertexShader, fragmentShader); //TODO deletes

    screenShader = new Shader("shaders/screen_vertex.glsl", "shaders/" + shader + ".glsl");

    checkGlError("Renderer::init");

    return true;
}

Renderer::~Renderer() {
    /* The destructor may be called after the context has already been
     * destroyed, in which case our objects have already been destroyed.
     *
     * If the context exists, it must be current. This only happens when we're
     * cleaning up after a failed init().
     */

    if(antialiasing){
        antialiasing->destroy();
        delete antialiasing;
    }
    if(phongShader && screenShader){
        delete phongShader;
        delete screenShader;
    }
    //TODO destroy VAOs

}

void Renderer::resize(int w, int h) {
    glViewport(0, 0, w, h);
    width = w;
    height = h;
    antialiasing->init(w, h);
    camera->setAspectRatio(((float) w / h));
}

void Renderer::createBuffers(tinyobj::attrib_t attrib) {

    LOGD("%d shapes", shapes.size());

    std::vector<float> buffer; //TODO float[] more performance
    // Loop over shapes
    int materialId = -1;
    unsigned int last_index_offset = 0;
    for (size_t s = 0; s < shapes.size(); s++) {
        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            int fv = shapes[s].mesh.num_face_vertices[f];

            // per-face material
            if (materialId != shapes[s].mesh.material_ids[f]) {
                MaterialVertices mv = {materialId, index_offset - last_index_offset};
                materialVertices.push_back(mv);
                materialId = shapes[s].mesh.material_ids[f];
                last_index_offset = index_offset;
            }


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
                buffer.push_back(vx);
                buffer.push_back(vy);
                buffer.push_back(vz);
                buffer.push_back(nx);
                buffer.push_back(ny);
                buffer.push_back(nz);
            }

            index_offset += fv;
        }
        //TODO may cause problems in models with more than 1 shape
        MaterialVertices mv = {materialId, index_offset - last_index_offset};
        materialVertices.push_back(mv);
    }


    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, buffer.size() * sizeof(float),
                 &buffer[0], GL_STATIC_DRAW);

    glVertexAttribPointer(VERTEX_INDEX, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(VERTEX_INDEX);
    // normal attribute
    glVertexAttribPointer(NORMAL_INDEX, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                          (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(NORMAL_INDEX);

    numTriangles = buffer.size() / 6;
    LOGD("%d triangles", numTriangles);

    //plane vertex buffer when using FBOS

    float quadVertices[] = { // vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
            // positions   // texCoords
            -1.0f, 1.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f,
            1.0f, -1.0f, 1.0f, 0.0f,

            -1.0f, 1.0f, 0.0f, 1.0f,
            1.0f, -1.0f, 1.0f, 0.0f,
            1.0f, 1.0f, 1.0f, 1.0f
    };

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void *) (2 * sizeof(float)));


}

void Renderer::setMaterial(tinyobj::material_t &material) {

    tinyobj::real_t ambx = material.ambient[0];
    tinyobj::real_t amby = material.ambient[1];
    tinyobj::real_t ambz = material.ambient[2];

    tinyobj::real_t diffx = material.diffuse[0];
    tinyobj::real_t diffy = material.diffuse[1];
    tinyobj::real_t diffz = material.diffuse[2];

    tinyobj::real_t specx = material.specular[0];
    tinyobj::real_t specy = material.specular[1];
    tinyobj::real_t specz = material.specular[2];

    phongShader->setVec3("material.ambient", glm::vec3(ambx, amby, ambz));
    phongShader->setVec3("material.diffuse", glm::vec3(diffx, diffy, diffz));
    phongShader->setVec3("material.specular", glm::vec3(specx, specy, specz));
    phongShader->setFloat("material.shininess", material.shininess);
}
