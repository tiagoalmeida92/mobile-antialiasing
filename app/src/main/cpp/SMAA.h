#ifndef NDK_OPENGL3_SMAA_H
#define NDK_OPENGL3_SMAA_H

#include "FrameBuffer.h"
#include "smaa/AreaTex.h"
#include "smaa/SearchTex.h"
#include "utils/myShader.h"
#include "utils/opengl.h"
#include "Renderer.h"
class Renderer;

class SMAA {
public:
    SMAA();

    void createTextures();

    GLuint areaTextureId;
    GLuint searchTextureId;

    void execute(FrameBuffer *inFrame, FrameBuffer *outFrame, Renderer *renderer, bool temporal = false, glm::vec4 subsampleIndices = glm::vec4(0));
    void executeTemporal(FrameBuffer *inFrame, FrameBuffer *outFrame, GLuint velocityBuffer,
                         Renderer *pRenderer, unsigned jitter, bool applySMAA);

    void createShaders();

    Shader *edgeDetection;
    Shader *blendingWeightCalculation;
    Shader *neightborhoodBlending;

    void createFramebuffers();

    FrameBuffer *edgesFbo;
    FrameBuffer *blendFbo;

    int width;
    int height;

    void setViewport(int width, int height);

    void createBuffers();

    GLuint vao;
    GLuint vbo;



    Shader *taa;
    FrameBuffer* prevFbo;
    FrameBuffer* prevVelocityFbo;
    Shader *velocityShader;
    FrameBuffer *smaaResultFbo;
};


#endif //NDK_OPENGL3_SMAA_H
