
#include <cmath>
#include "Antialiasing.h"

Antialiasing::Antialiasing(unsigned int samples) {
    this->samples = samples;
}

void Antialiasing::init(unsigned int width, unsigned int height) {

    this->originalWidth = width;
    this->originalHeight = height;
    LOGD("Original resolution %d x %d", width, height);
    this->aaWidth = (GLsizei) (width * sqrt(samples));
    this->aaHeight = (GLsizei) (height * sqrt(samples));
    LOGD("Super sampled resolution %d x %d", aaWidth, aaHeight);

    glGenFramebuffers(1, &fbo);

    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    //glReadPixels() to read frameBuffer to memory

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, aaWidth, aaHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    unsigned int rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, aaWidth, aaHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);


    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        LOGD("ERROR::FRAMEBUFFER:: Framebuffer is not complete!");

    glBindFramebuffer(GL_FRAMEBUFFER, 0);


}

void Antialiasing::bind() {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, aaWidth, aaHeight);
}


void Antialiasing::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, originalWidth, originalHeight);
}

void Antialiasing::destroy() {
    //glDeleteFramebuffers(1, &fbo); TODO
}

GLuint Antialiasing::getTextureId() {
    return texture;
}

int Antialiasing::getSamples() {
    return samples;
}
