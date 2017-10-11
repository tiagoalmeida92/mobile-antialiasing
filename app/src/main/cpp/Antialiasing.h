#ifndef NDK_OPENGL3_ANTIALIASING_H
#define NDK_OPENGL3_ANTIALIASING_H

#include "utils/opengl.h"

class Antialiasing {


    void init(unsigned int width, unsigned int height);

    GLuint fbo;

public:
    Antialiasing(unsigned int width, unsigned int height);

    void bind();

    void unbind();

    void destroy();

    GLuint getTextureId();

    GLuint texture;
};


#endif //NDK_OPENGL3_ANTIALIASING_H
