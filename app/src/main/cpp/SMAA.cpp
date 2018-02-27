#include "SMAA.h"


SMAA::SMAA() {
    createTextures();
    createShaders();
}

void SMAA::createTextures() {
    glGenTextures(1, &areaTextureId);
    glBindTexture(GL_TEXTURE_2D, areaTextureId);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, AREATEX_WIDTH, AREATEX_HEIGHT, 0, GL_RG,
                 GL_UNSIGNED_BYTE, areaTexBytes);

    glGenTextures(1, &searchTextureId);
    glBindTexture(GL_TEXTURE_2D, searchTextureId);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, SEARCHTEX_WIDTH, SEARCHTEX_HEIGHT, 0, GL_RED,
                 GL_UNSIGNED_BYTE, areaTexBytes);

}

void SMAA::createShaders() {
    //"shaders/smaa/smaa.glsl"
    edgeDetection = new Shader("shaders/smaa/edge_detection_vert.glsl",
                               "shaders/smaa/edge_detection_frag.glsl");
/*    blendingWeightCalculation = new Shader("shaders/smaa/blend_height_calc_vert.glsl",
                                           "shaders/smaa/blend_height_calc_frag.glsl");
    neightborhoodBlending = new Shader("shaders/smaa/neighborhood_blending_vert.glsl",
                                       "shaders/smaa/neighborhood_blending_frag.glsl");*/
}

void SMAA::setViewport(int width, int height) {
    SMAA::width = width;
    SMAA::height = height;
    createFramebuffers();
}


void SMAA::createFramebuffers() {
    edgesFbo = new FrameBuffer();
    edgesFbo->init(false, width, height);
    blendFbo = new FrameBuffer();
    blendFbo->init(false, width, height);
}

void SMAA::execute(FrameBuffer *inFrame, FrameBuffer *outFrame) {
    outFrame->bind();
    edgeDetection->use();
    glActiveTexture(GL_TEXTURE0);
    edgeDetection->setInt("screenTexture", 0);
    edgeDetection->setVec4("inverseScreenSize", glm::vec4(1.0f / width, 1.0f / height, 0.0f, 0.0f));
    glBindTexture(GL_TEXTURE_2D, inFrame->getTextureId());



}




