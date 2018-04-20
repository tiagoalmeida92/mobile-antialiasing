#define TINYOBJLOADER_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION

#include "Renderer.h"

#define isTemporalTechnique(technique) technique == SMAAT2x || technique == TAA


static const int VERTEX_INDEX = 0;
static const int NORMAL_INDEX = 1;
static const int TEXCOORDS_INDEX = 2;

static const float ANIMATION_TIME = 60000.0f;

enum AATechniques {
    NOAA, SSAA, MSAA, FXAA, SMAA1x, SMAAT2x, TAA
};

static int const SSAA_FACTOR = 2; // SSAA 4x

Renderer::Renderer(RendererOptions options)
        : mEglContext(eglGetCurrentContext()) {
    background = glm::vec4(0.2f, 0.2f, 0.3f, 1.0f);
    last_frame_ms = 0;
    current_animation_angle = 0;
    cycle_ms = 0;
    zoomSize = 50;
    zoomCenterX = zoomSize / 2;
    zoomCenterY = zoomSize / 2;
    camera = new Camera(45, 3, 1.0f, 1000);

    this->lightPos = glm::vec3(0.0f, 5.0f, 5.0f);

    this->aaTechnique = options.aaTechnique;
    this->aaTechnique2 = options.aaTechnique2;
    this->model = options.model;
    this->movingCamera = options.movingCamera;
    frameBuffer = new FrameBuffer(aaTechnique == MSAA, isTemporalTechnique(aaTechnique));
    frameBuffer2 = new FrameBuffer(aaTechnique2 == MSAA, isTemporalTechnique(aaTechnique2));
    defaultFrameBuffer = new FrameBuffer();
    defaultFrameBuffer->fbo = 0;
    aaResultFrameBuffer = new FrameBuffer();
    aaResultFrameBuffer2 = new FrameBuffer();
    shader = findShader(aaTechnique);
    shader2 = findShader(aaTechnique2);
    smaa = new SMAA();

    if (model.compare("cage") == 0) {
        modelMatrix = cageMatrix;
    } else if (model.compare("sponza") == 0) {
        modelMatrix = sponzaMatrix;
    } else if (model.compare("hairball") == 0) {
        modelMatrix = hairBallMatrix;
    } else if (model.compare("cube") == 0) {
        modelMatrix = cubeMatrix;
    } else {
        modelMatrix = bikeMatrix;
    }
}

Renderer *createRenderer(RendererOptions options) {
    Renderer *renderer = new Renderer(options);
    if (!renderer->init()) {
        delete renderer;
        return NULL;
    }
    return renderer;
}

void Renderer::render() {
    renderWithAATechnique(aaTechnique, frameBuffer, defaultFrameBuffer, aa1ScreenShader);

    //blitFbo(aaResultFrameBuffer->getId(), aaResultFrameBuffer->getTextureId(), 0);

//    glBindFramebuffer(GL_READ_FRAMEBUFFER, aaResultFrameBuffer->getId());
//    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
//    glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_LINEAR);
//
//    if (aaTechnique != aaTechnique2) {
//        // zoom rectangle
//        int invertedY = std::abs((int) zoomCenterY - height - 1);
//        int startX = clamp(zoomCenterX - zoomSize / 2, 0, width - zoomSize);
//        int startY = clamp(invertedY - zoomSize / 2, 0, height - zoomSize);
//        int endX = clamp(zoomCenterX + zoomSize / 2, zoomSize, width - 1);
//        int endY = clamp(invertedY + zoomSize / 2, zoomSize, height - 1);
//        //First technique zoom
//        glBlitFramebuffer(startX, startY, endX, endY, 10, 330, 310, 630, GL_COLOR_BUFFER_BIT,
//                          GL_NEAREST);
//        renderWithAATechnique(aaTechnique2, frameBuffer2, aaResultFrameBuffer2, aa2screenShader);
//        glBindFramebuffer(GL_READ_FRAMEBUFFER, aaResultFrameBuffer2->getId());
//        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
//        //Second technique zoom
//        glBlitFramebuffer(startX, startY, endX, endY, 10, 10, 310, 310, GL_COLOR_BUFFER_BIT,
//                          GL_NEAREST);
//    }
    camera->incJitterPosition();
    glUseProgram(0);
    checkGlError("Renderer::render");
}

void Renderer::renderWithAATechnique(unsigned technique, FrameBuffer *fbo, FrameBuffer *outFbo,
                                     Shader *screenShader) {
    /* First pass: draw scene to framebuffer */
    fbo->bind();
    if (technique == SSAA) {
        glViewport(0, 0, width * SSAA_FACTOR, height * SSAA_FACTOR);
    } else {
        glViewport(0, 0, width, height);
    }
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glBindVertexArray(sceneVAO);
    phongShader->use();
    drawScene(isTemporalTechnique(technique), isTemporalTechnique(technique));
    //fbo->unbind();
    /* Second pass: apply AA technique */
    outFbo->bind();
    if (technique == MSAA) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo->getId());
        glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    } else if (technique == SMAA1x) {
        smaa->execute(fbo, outFbo, this);
    } else if (isTemporalTechnique(technique)) {
        smaa->executeTemporal(fbo, outFbo, fbo->getVelocityTextureId(), this,
                              camera->getJitterPosition(), technique == SMAAT2x);
    } else {
        glViewport(0, 0, width, height);
        glClearColor(background.r, background.g, background.b, background.a);
        glClear(GL_COLOR_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);
        glBindVertexArray(quadVAO);
        screenShader->use();
        if (technique == SSAA) {
            screenShader->setFloat("aaSamples", SSAA_FACTOR * SSAA_FACTOR);
        }
        screenShader->setInt("screenTexture", 0);
        screenShader->setVec2("inverseScreenSize",
                              glm::vec2(1 / (float) width, 1 / (float) height));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, fbo->getTextureId());
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }
    checkGlError("Renderer::renderWithAATechnique");
}

void Renderer::drawScene(bool jitter, bool generateVelocityVectors) {
    float delta = 1;
    if (movingCamera) {
        uint64_t nowMs = getTimeMs();
        delta = nowMs - last_frame_ms;
        if (last_frame_ms > 0) {
            cycle_ms += delta;
            if (cycle_ms >= ANIMATION_TIME) {
                cycle_ms = 0;
            }
            current_animation_angle = 360 * (cycle_ms / ANIMATION_TIME);
            camera->setRotationY(
                    glm::rotate(glm::radians(-current_animation_angle), glm::vec3(0, 1, 0)));
        }
        last_frame_ms = nowMs;
    }
    phongShader->setMat4("Model", modelMatrix);
    phongShader->setMat4("NormalMatrix", transpose(inverse(modelMatrix)));


    glm::mat4 viewMatrix = camera->getViewMatrix();
    glm::mat4 projectionMatrix = camera->getProjectionMatrix();
    if (jitter) {
        projectionMatrix = camera->jitter();
    }
    phongShader->setMat4("V", viewMatrix);
    phongShader->setMat4("P", projectionMatrix);
    phongShader->setBool("calculateVelocity", generateVelocityVectors);
    if (generateVelocityVectors) {
        phongShader->setMat4("u_unjitteredProjectionMatrix", camera->getProjectionMatrix());
        phongShader->setMat4("u_mPreviousMVP", previousMVPMatrix);
        delta = clamp(delta / 1000.0f, 1.0f / 60.0f, 1.0f / 15.0f);
        float expFPS = 0.5f * (1.0f / delta);
        phongShader->setFloat("u_fHalfExposureXFramerate", expFPS);
    }
    previousMVPMatrix = camera->getProjectionMatrix() * camera->getViewMatrix() * modelMatrix;
    phongShader->setVec3("viewPos", camera->getPosition());
    phongShader->setVec3("light.position", lightPos);
    phongShader->setVec3("light.ambient", glm::vec3(0.65f));
    phongShader->setVec3("light.diffuse", glm::vec3(1.00f));
    phongShader->setVec3("light.specular", glm::vec3(1.00f));

    glBindVertexArray(sceneVAO);
    glBindBuffer(GL_ARRAY_BUFFER, sceneVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glEnableVertexAttribArray(VERTEX_INDEX);
    glEnableVertexAttribArray(NORMAL_INDEX);
#ifndef HAIRBALL
    glEnableVertexAttribArray(TEXCOORDS_INDEX);
#endif
    for (int i = 0; i < sceneNodes.size(); ++i) {
        SceneNode &object = sceneNodes[i];
        if (materials.size() > 0) {
            setMaterial(materials[object.material_id], object);
        } else {
            tinyobj::material_t material = getDefaultMaterial();
            setMaterial(material, object);
        }
        glDrawRangeElements(GL_TRIANGLES, object.startPosition, object.endPosition,
                            (object.endPosition - object.startPosition), GL_UNSIGNED_INT,
                            (void *) (object.startPosition * sizeof(GLuint)));
    }
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glDisableVertexAttribArray(VERTEX_INDEX);
    glDisableVertexAttribArray(NORMAL_INDEX);

#ifndef HAIRBALL
    glDisableVertexAttribArray(TEXCOORDS_INDEX);
#endif

}

bool Renderer::init() {
    glEnable(GL_DEPTH_TEST); // Enable depth test
    glDepthFunc(GL_LESS); // Accept fragment if it closer to the camera than the former one
    glEnable(GL_CULL_FACE); // Cull triangles which normal is not towards the camera

    std::string objFile = "meshes/" + model + ".obj";
    std::string mtlFile = "meshes/" + model + ".mtl";
    bool isFilePresent = gHelperObject->ExtractAssetReturnFilename(objFile, objFile);
    bool isMtlFilePresent = gHelperObject->ExtractAssetReturnFilename(mtlFile, mtlFile);
    if (isMtlFilePresent) {
        mtlFile = mtlFile.substr(0, mtlFile.find_last_of("\\/") + 1);
    }

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;

    std::string err;
    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, objFile.c_str(),
                                mtlFile.c_str());
    if (!err.empty()) { // `err` may contain warning message.
        LOGE("%s", err.c_str());
    }
    if (!ret) {
        exit(1);
    }

    LOGD("Model - %s", model.c_str());
    LOGD("# of vertices  = %d", (int) (attrib.vertices.size()) / 3);
    LOGD("# of normals   = %d", (int) (attrib.normals.size()) / 3);
    LOGD("# of texcoords = %d", (int) (attrib.texcoords.size()) / 2);
    LOGD("# of materials = %d", (int) materials.size());
    LOGD("# of shapes    = %d", (int) shapes.size());

    createBuffers(attrib, shapes);

    std::string vertexShader = "shaders/vertex.glsl";
    std::string fragmentShader = "shaders/phong.glsl";
    phongShader = new Shader(vertexShader, fragmentShader);
    aa1ScreenShader = new Shader("shaders/screen_vertex.glsl", "shaders/" + shader + ".glsl");
    aa2screenShader = new Shader("shaders/screen_vertex.glsl", "shaders/" + shader2 + ".glsl");
    blitShader = new Shader("shaders/screen_vertex.glsl", "shaders/passthrough.glsl");

    checkGlError("Renderer::init");

    return true;
}

void Renderer::resize(int w, int h) {
    width = w;
    height = h;
    if (aaTechnique == SSAA) {
        frameBuffer->init(w * SSAA_FACTOR, h * SSAA_FACTOR);
    } else {
        frameBuffer->init(w, h);
    }
    if (aaTechnique != aaTechnique2) {
        if (aaTechnique2 == SSAA) {
            frameBuffer2->init(w * SSAA_FACTOR, h * SSAA_FACTOR);
        } else {
            frameBuffer2->init(w, h);
        }

    }
    aaResultFrameBuffer->init(w, h);
    aaResultFrameBuffer2->init(w, h);
    smaa->setViewport(w, h);
    camera->setScreenSize(w, h);
    LOGD("Resize %d x %d", w, h);
}

void Renderer::createBuffers(tinyobj::attrib_t &attrib, std::vector<tinyobj::shape_t> &shapes) {

    if (sceneNodes.size() > 0) {
        return;
    }

    GLuint startPosition = 0;

    std::vector<Vertex> vertexData;  // pos(3float), normal(3float), tx(2float)

    for (size_t s = 0; s < shapes.size(); s++) {

        int materialId, lastMaterialId = 0;

        if (shapes[s].mesh.material_ids.size() > 0) {
            materialId = lastMaterialId = shapes[s].mesh.material_ids[0];
        }

        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {

            lastMaterialId = materialId;
            materialId = shapes[s].mesh.material_ids[f];

            if (materialId != lastMaterialId) {
                SceneNode o;
                o.vertexDataSize = vertexData.size();
                o.vertexData = new Vertex[o.vertexDataSize];
                memcpy((void *) o.vertexData, (void *) vertexData.data(),
                       sizeof(Vertex) * o.vertexDataSize);
                o.startPosition = startPosition;
                startPosition += o.vertexDataSize;
                o.endPosition = o.startPosition + (GLuint) o.vertexDataSize;
                o.material_id = lastMaterialId;
                sceneNodes.push_back(o);
                vertexData.clear();
            }
            // Loop over vertices in the face.
            for (size_t v = 0; v < 3; v++) {
                Vertex vertex;
                // access to vertex
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                tinyobj::real_t vx = attrib.vertices[3 * idx.vertex_index + 0];
                tinyobj::real_t vy = attrib.vertices[3 * idx.vertex_index + 1];
                tinyobj::real_t vz = attrib.vertices[3 * idx.vertex_index + 2];

                vertex.vertex[0] = vx;
                vertex.vertex[1] = vy;
                vertex.vertex[2] = vz;

                if (idx.normal_index * 3 < attrib.normals.size()) {
                    tinyobj::real_t nx = attrib.normals[3 * idx.normal_index + 0];
                    tinyobj::real_t ny = attrib.normals[3 * idx.normal_index + 1];
                    tinyobj::real_t nz = attrib.normals[3 * idx.normal_index + 2];

                    vertex.normal[0] = nx;
                    vertex.normal[1] = ny;
                    vertex.normal[2] = nz;
                } else {
                    vertex.normal[0] = 0;
                    vertex.normal[1] = 0;
                    vertex.normal[2] = 0;
                }
#ifndef HAIRBALL
                if (idx.texcoord_index * 2 < attrib.texcoords.size()) {
                    tinyobj::real_t tx = attrib.texcoords[2 * idx.texcoord_index + 0];
                    tinyobj::real_t ty = attrib.texcoords[2 * idx.texcoord_index + 1];
                    vertex.textureCoordinate[0] = tx;
                    vertex.textureCoordinate[1] = ty;
                } else {
                    vertex.textureCoordinate[0] = 0.0f;
                    vertex.textureCoordinate[1] = 0.0f;
                }
#endif
                vertexData.push_back(vertex);
            }
            index_offset += 3;

            if (f == shapes[s].mesh.num_face_vertices.size() - 1) {
                SceneNode o;
                o.vertexDataSize = vertexData.size();
                if (shapes.size() > 1) {
                    o.vertexData = new Vertex[o.vertexDataSize];
                    memcpy((void *) o.vertexData, (void *) vertexData.data(),
                           sizeof(Vertex) * o.vertexDataSize);
                    vertexData.clear();
                }
                o.startPosition = startPosition;
                startPosition += (GLuint) o.vertexDataSize;
                o.endPosition = o.startPosition + (GLuint) o.vertexDataSize;
                o.material_id = lastMaterialId;
                sceneNodes.push_back(o);

            }

        }

    }

    //Load textures
    for (int i = 0; i < sceneNodes.size(); i++) {
        if (materials.size() > 0 && sceneNodes[i].material_id >= 0) {
            std::string diffuseTextureName = materials[sceneNodes[i].material_id].diffuse_texname;
            std::string specularTextureName = materials[sceneNodes[i].material_id].specular_texname;
            if (diffuseTextureName.size() > 0)
                addTexture(diffuseTextureName, &sceneNodes[i].diffuseTextureId);
//            if (specularTextureName.size() > 0)
//                addTexture(specularTextureName, &sceneNodes[i].specularTextureId);
        }
    }
    addTexture("textures/test/fxaa.png", &testTextureId); //TODO temp
    // populate vertexData and indices from sceneNodes

    if (sceneNodes.size() == 1) {
        for (int i = 0; i < vertexData.size(); ++i) {
            indices.push_back(indices.size());
        }
    } else {
        for (int i = 0; i < sceneNodes.size(); i++) {
            for (int j = 0; j < sceneNodes[i].vertexDataSize; j++) {
                Vertex v;
                memcpy((void *) &v, (void *) &sceneNodes[i].vertexData[j], sizeof(Vertex));
                vertexData.push_back(v);
                indices.push_back(indices.size());
            }
            delete[] sceneNodes[i].vertexData;
        }
    }
    glGenVertexArrays(1, &sceneVAO);
    glBindVertexArray(sceneVAO);
    glGenBuffers(1, &sceneVBO);
    glBindBuffer(GL_ARRAY_BUFFER, sceneVBO);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(Vertex), &vertexData[0],
                 GL_STATIC_DRAW);
    vertexData.clear();
    // vertex attribute
    glEnableVertexAttribArray(VERTEX_INDEX);
    glVertexAttribPointer(VERTEX_INDEX, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) 0);
    // normal attribute
    glEnableVertexAttribArray(NORMAL_INDEX);
    glVertexAttribPointer(NORMAL_INDEX, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void *) (sizeof(float) * 3));
#ifndef HAIRBALL
    //texcoords attribute
    glEnableVertexAttribArray(TEXCOORDS_INDEX);
    glVertexAttribPointer(TEXCOORDS_INDEX, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void *) (sizeof(float) * 6));
#endif
    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * indices.size(), &indices[0],
                 GL_STATIC_DRAW);

    //plane vertex buffer when using FBOS
    float quadVertices[] = { // vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
            // positions   // texCoords
            -1.0f, 3.0f, 0.0f, 2.0f,
            -1.0f, -1.0f, 0.0f, 0.0f,
            3.0f, -1.0f, 2.0f, 0.0f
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
    checkGlError("Renderer::createBuffers");
}

void Renderer::addTexture(std::string textureName, GLuint *textureId) {

    if (textureCache.find(textureName) != textureCache.end()) {
        *textureId = textureCache[textureName];
        return;
    }

    std::string originalName = textureName;

    bool isFilePresent = gHelperObject->ExtractAssetReturnFilename(textureName, textureName);
    if (!isFilePresent) {
        LOGD("Texture file not found %s", textureName.c_str());
        return;
    }
    LOGD("Loading texture file %s", textureName.c_str());
    stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char *data = stbi_load(textureName.c_str(), &width, &height, &nrChannels, 0);

    glGenTextures(1, textureId);
    glBindTexture(GL_TEXTURE_2D, *textureId);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else {
        LOGD("Image load failed %s", textureName.c_str());
    }
    stbi_image_free(data);

    textureCache[originalName] = *textureId;

}

void Renderer::setMaterial(tinyobj::material_t &material, SceneNode &node) {

    tinyobj::real_t ambx = material.ambient[0];
    tinyobj::real_t amby = material.ambient[1];
    tinyobj::real_t ambz = material.ambient[2];

    tinyobj::real_t diffx = material.diffuse[0];
    tinyobj::real_t diffy = material.diffuse[1];
    tinyobj::real_t diffz = material.diffuse[2];

    tinyobj::real_t specx = material.specular[0];
    tinyobj::real_t specy = material.specular[1];
    tinyobj::real_t specz = material.specular[2];

    if (material.diffuse_texname.size() > 0) {
        phongShader->setBool("material.hasDiffuseTexture", true);
        phongShader->setInt("material.diffuseTexture", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, node.diffuseTextureId);
    } else {
        phongShader->setBool("material.hasDiffuseTexture", false);
        phongShader->setVec3("material.diffuse", glm::vec3(diffx, diffy, diffz));
    }
//    if (material.specular_texname.size() > 0) {
//        phongShader->setBool("material.hasSpecularTexture", true);
//        phongShader->setInt("material.specularTexture", 1);
//        glActiveTexture(GL_TEXTURE1);
//        glBindTexture(GL_TEXTURE_2D, node.specularTextureId);
//        phongShader->setBool("material.hasSpecularTexture", false);
//        phongShader->setVec3("material.specular", glm::vec3(specx, specy, specz));
//    } else {
    phongShader->setBool("material.hasSpecularTexture", false);
    phongShader->setVec3("material.specular", glm::vec3(specx, specy, specz));
//    }

    phongShader->setVec3("material.ambient", glm::vec3(ambx, amby, ambz));
    phongShader->setFloat("material.shininess", material.shininess);
}

tinyobj::material_t Renderer::getDefaultMaterial() {
    tinyobj::material_t material = tinyobj::material_t();
    float ambient = 1;
    material.ambient[0] = ambient;
    material.ambient[1] = ambient;
    material.ambient[2] = ambient;

    float diffuse = 1;
    material.diffuse[0] = diffuse;
    material.diffuse[1] = diffuse;
    material.diffuse[2] = diffuse;

    float specular = 1;
    material.specular[0] = specular;
    material.specular[1] = specular;
    material.specular[2] = specular;

    material.shininess = 7.84f;

    return material;
}

Renderer::~Renderer() {
    /* The destructor may be called after the context has already been
     * destroyed, in which case our objects have already been destroyed.
     *
     * If the context exists, it must be current. This only happens when we're
     * cleaning up after a failed init().
     */
    LOGD("~Renderer()");
/*    if (frameBuffer) {
        frameBuffer->destroy();
        delete frameBuffer;
    }
    //scene
    glBindVertexArray(sceneVAO);
    glDisableVertexAttribArray(VERTEX_INDEX);
    glDisableVertexAttribArray(NORMAL_INDEX);
    glDisableVertexAttribArray(TEXCOORDS_INDEX);
    glDeleteBuffers(1, &sceneVBO);
    glDeleteVertexArrays(1, &sceneVAO);
    //Quad
    glBindVertexArray(quadVAO);
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDeleteBuffers(1, &quadVBO);
    glDeleteVertexArrays(1, &quadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    for(std::map<std::string, GLuint>::const_iterator it = textureCache.begin(); it != textureCache.end(); ++it){
        glDeleteTextures(1, &it->second);
    }

    if (phongShader && screenShader) {
        delete phongShader;
        delete screenShader;
    }*/
}

void Renderer::zoom(float x, float y) {
    zoomCenterX = (unsigned int) x;
    zoomCenterY = (unsigned int) y;
}

std::string Renderer::findShader(unsigned int technique) {
    switch (technique) {
        case SSAA:
            return "supersampling";
        case FXAA:
            return "FXAA_DefaultES";
        case MSAA:
        case NOAA:
        default:
            return "passthrough";
    }
}

void Renderer::blitFbo(GLuint fboSrc, GLuint texSrc, GLuint fboDst) {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fboSrc);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fboDst);
    glViewport(0, 0, width, height);
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    glBindVertexArray(quadVAO);
    blitShader->use();
    blitShader->setInt("screenTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texSrc);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Renderer::debugTexture(GLuint fboSrc, GLuint texSrc) {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fboSrc);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glViewport(0, 0, width, height);
    glClearColor(background.r, background.g, background.b, background.a);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    glBindVertexArray(quadVAO);
    blitShader->use();
    blitShader->setInt("screenTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texSrc);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}