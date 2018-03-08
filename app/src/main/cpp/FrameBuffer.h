#ifndef NDK_OPENGL3_ANTIALIASING_H
#define NDK_OPENGL3_ANTIALIASING_H

#include "utils/opengl.h"

class FrameBuffer {
public:

    FrameBuffer(bool msaa = false, bool generateVelocity = false);
    void init(int width, int height);
    GLuint getId();
    GLuint getVelocityTextureId();
    void bind();
    void unbind();
    void destroy();
    GLuint getTextureId();

    GLuint fbo;
    GLuint texture;
    GLuint velocityBuffer;

    bool msaa;
    bool generateVelocity;
};


#endif //NDK_OPENGL3_ANTIALIASING_H
