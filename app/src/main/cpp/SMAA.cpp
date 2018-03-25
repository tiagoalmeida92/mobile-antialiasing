#include "SMAA.h"

SMAA::SMAA() {
    createTextures();
    createShaders();
    createBuffers();
}

void SMAA::createTextures() {

    std::vector<unsigned char> areaTexBuffer(AREATEX_SIZE);
    for (unsigned int y = 0; y < AREATEX_HEIGHT; y++) {
        unsigned int srcY = AREATEX_HEIGHT - 1 - y;
        //unsigned int srcY = y;
        memcpy(&areaTexBuffer[y * AREATEX_PITCH], areaTexBytes + srcY * AREATEX_PITCH,
               AREATEX_PITCH);
    }

    glGenTextures(1, &areaTextureId);
    glBindTexture(GL_TEXTURE_2D, areaTextureId);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, AREATEX_WIDTH, AREATEX_HEIGHT, 0, GL_RG,
                 GL_UNSIGNED_BYTE, &areaTexBuffer[0]);

    std::vector<unsigned char> searchTexBuffer(SEARCHTEX_SIZE);
    for (unsigned int y = 0; y < SEARCHTEX_HEIGHT; y++) {
        unsigned int srcY = SEARCHTEX_HEIGHT - 1 - y;
        //unsigned int srcY = y;
        memcpy(&searchTexBuffer[y * SEARCHTEX_PITCH], searchTexBytes + srcY * SEARCHTEX_PITCH,
               SEARCHTEX_PITCH);
    }

    glGenTextures(1, &searchTextureId);
    glBindTexture(GL_TEXTURE_2D, searchTextureId);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, SEARCHTEX_WIDTH, SEARCHTEX_HEIGHT, 0, GL_RED,
                 GL_UNSIGNED_BYTE, &searchTexBuffer[0]);

}

void SMAA::createShaders() {
    //"shaders/smaa/smaa.glsl"
    edgeDetection = new Shader("shaders/smaa/edge_detection_vert.glsl",
                               "shaders/smaa/edge_detection_frag.glsl");
    blendingWeightCalculation = new Shader("shaders/smaa/blend_weight_calc_vert.glsl",
                                           "shaders/smaa/blend_weight_calc_frag.glsl");
    neightborhoodBlending = new Shader("shaders/smaa/neighborhood_blending_vert.glsl",
                                       "shaders/smaa/neighborhood_blending_frag.glsl");
    taa = new Shader("shaders/smaa/taa_vert.glsl",
                     "shaders/smaa/taa_frag.glsl");
}

void SMAA::setViewport(int width, int height) {
    SMAA::width = width;
    SMAA::height = height;
    createFramebuffers();
}


void SMAA::createFramebuffers() {
    edgesFbo = new FrameBuffer();
    edgesFbo->init(width, height);
    blendFbo = new FrameBuffer();
    blendFbo->init(width, height);
    prevFbo = new FrameBuffer();
    prevFbo->init(width, height);
    prevVelocityFbo = new FrameBuffer();
    prevVelocityFbo->init(width, height);
    smaaResultFbo = new FrameBuffer();
    smaaResultFbo->init(width, height);
}

void SMAA::execute(FrameBuffer *inFrame, FrameBuffer *outFrame, Renderer *renderer, bool temporal, glm::vec4 subsampleIndices) {
    glm::vec4 background = renderer->background;
    glm::vec4 screenMetrics = glm::vec4(1.0f / width, 1.0f / height, width, height);

    //First pass Edge detection
    edgesFbo->bind();
    glViewport(0, 0, width, height);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    edgeDetection->use();

    edgeDetection->setVec4("screenMetrics", screenMetrics);
    edgeDetection->setInt("screenTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inFrame->getTextureId());
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    //Second pass Blending Weight calculation
    blendFbo->bind();
    glViewport(0, 0, width, height);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    blendingWeightCalculation->use();

    blendingWeightCalculation->setInt("edgesTex", 0);
    blendingWeightCalculation->setInt("areaTex", 1);
    blendingWeightCalculation->setInt("searchTex", 2);
    blendingWeightCalculation->setVec4("screenMetrics", screenMetrics);
    //for temporal, default vec4(0)
    blendingWeightCalculation->setVec4("subsampleIndices", subsampleIndices);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, edgesFbo->getTextureId());
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, areaTextureId);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, searchTextureId);

    glDrawArrays(GL_TRIANGLES, 0, 3);

    //Third pass Neighborhood blending
    outFrame->bind();
    glViewport(0, 0, width, height);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    neightborhoodBlending->use();
    neightborhoodBlending->setInt("colorTex", 0);
    neightborhoodBlending->setInt("blendTex", 1);
    neightborhoodBlending->setVec4("screenMetrics", screenMetrics);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, inFrame->getTextureId());
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, blendFbo->getTextureId());

    glDrawArrays(GL_TRIANGLES, 0, 3);

}

void SMAA::executeTemporal(FrameBuffer *inFrame, FrameBuffer *outFrame, GLuint velocityBuffer,
                           Renderer *renderer, unsigned jitter, bool applySMAA) {

    FrameBuffer * fbo = inFrame;

    if(applySMAA) {
/*      *    @SUBSAMPLE_INDICES
        *
        *    | S# |  Camera Jitter   |  subsampleIndices    |
        *    +----+------------------+---------------------+
        *    |  0 |  ( 0.25, -0.25)  |  float4(1, 1, 1, 0)  |
        *    |  1 |  (-0.25,  0.25)  |  float4(2, 2, 2, 0)  |*/

        execute(inFrame, smaaResultFbo, renderer, true, jitter % 2 == 0 ? glm::vec4(1, 1, 1, 0): glm::vec4(2, 2, 2, 0));
        fbo = smaaResultFbo;
    }


    //Resolve temporal AA
    outFrame->bind();
    glViewport(0, 0, width, height);
    glClearColor(0,0,0,0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    taa->use();
    taa->setInt("colorTex", 0);
    taa->setInt("colorTexPrev", 1);
    taa->setInt("velocityTex", 2);
    taa->setInt("velocityTexPrev", 3);
    glm::vec4 screenMetrics = glm::vec4(1.0f / width, 1.0f / height, width, height);
    taa->setVec4("screenMetrics", screenMetrics);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, fbo->getTextureId());
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, prevFbo->getTextureId());
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, velocityBuffer);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, prevVelocityFbo->getTextureId());

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    renderer->blitFbo(fbo->getId(), fbo->getTextureId(), prevFbo->getId());
    renderer->blitFbo(inFrame->getId(), inFrame->getVelocityTextureId(), prevVelocityFbo->getId());

    //Copy to prevFrame
//    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo->getId());
//    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, prevFbo->getId());
//    glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_LINEAR);

}

void SMAA::createBuffers() {
    float quadVertices[] = { // vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
            // positions   // texCoords
            -1.0f, -1.0f, 0.0f, 0.0f,
            -1.0f, 3.0f, 0.0f, 2.0f,
            3.0f, -1.0f, 2.0f, 0.0f
    };
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vao);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void *) (2 * sizeof(float)));
}




