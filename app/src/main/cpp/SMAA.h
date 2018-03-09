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

    void execute(FrameBuffer *inFrame, FrameBuffer *outFrame, Renderer *renderer);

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

    void executeTemporal(FrameBuffer *inFrame, FrameBuffer *outFrame, GLuint velocityBuffer,
                             Renderer *pRenderer, bool applySMAA);

    Shader *taa;
    FrameBuffer* prevFbo;
    FrameBuffer* velocityFbo;
    Shader *velocityShader;
    FrameBuffer *smaaResultFbo;
};


#endif //NDK_OPENGL3_SMAA_H
