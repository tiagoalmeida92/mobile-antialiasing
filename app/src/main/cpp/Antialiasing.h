#ifndef NDK_OPENGL3_ANTIALIASING_H
#define NDK_OPENGL3_ANTIALIASING_H

#include "utils/opengl.h"

class Antialiasing {


    GLuint fbo;

public:

    void bind();

    void unbind();

    void destroy();

    GLuint getTextureId();

    GLuint texture;

    void init(unsigned int width, unsigned int height);

    unsigned int samples;
    GLsizei aaWidth;
    GLsizei aaHeight;

    unsigned int originalWidth;
    unsigned int originalHeight;

    Antialiasing(unsigned int samples);

    int getSamples();
};


#endif //NDK_OPENGL3_ANTIALIASING_H
