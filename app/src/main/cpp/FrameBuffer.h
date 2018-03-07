#ifndef NDK_OPENGL3_ANTIALIASING_H
#define NDK_OPENGL3_ANTIALIASING_H

#include "utils/opengl.h"

class FrameBuffer {

    GLuint fbo;

public:

    void bind();

    void unbind();

    void destroy();

    GLuint getTextureId();
    GLuint getDepthTextureId();

    GLuint texture;
    GLuint depthTexture;

    void init(bool msaa, int width, int height);

    FrameBuffer();

    GLuint getId();

    GLuint velocityBuffer;

    GLuint getVelocityTextureId();
};


#endif //NDK_OPENGL3_ANTIALIASING_H
