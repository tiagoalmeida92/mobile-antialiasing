#include "FrameBuffer.h"

FrameBuffer::FrameBuffer() {
}

void FrameBuffer::init(int width, int height) {

    LOGD("Framebuffer resolution %d x %d", width, height);

    glGenFramebuffers(1, &fbo);

    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    //glReadPixels() to read frameBuffer to memory

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    unsigned int rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);


    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        LOGD("ERROR::FRAMEBUFFER:: Framebuffer is not complete!");




//    GLint result;
//    glGetFramebufferAttachmentParameteriv(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING, &result);
//
//    LOGD("GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING %d", result);
//    LOGD("GL_SRGB %d", GL_SRGB);
//    LOGD("GL_LINEAR  %d", GL_LINEAR);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

//    glGetFramebufferAttachmentParameteriv(GL_DRAW_FRAMEBUFFER, GL_BACK, GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING, &result);
//
//    LOGD("GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING %d", result);
//    LOGD("GL_SRGB %d", GL_SRGB);
//    LOGD("GL_LINEAR  %d", GL_LINEAR);

}

void FrameBuffer::bind() {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
}


void FrameBuffer::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FrameBuffer::destroy() {
    glDeleteFramebuffers(1, &fbo);
}

GLuint FrameBuffer::getTextureId() {
    return texture;
}

GLuint FrameBuffer::getId() {
    return fbo;
}

