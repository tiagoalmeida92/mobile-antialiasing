#ifndef NDKTEST_SHADER_H
#define NDKTEST_SHADER_H

#include <stdlib.h>

#include <GLES3/gl31.h>
#include <GLES3/gl3ext.h>
#include <EGL/egl.h>

#include "logger.h"

extern void printGlString(const char *name, GLenum s);
extern bool checkGlError(const char* funcName);
extern GLuint createShader(GLenum shaderType, const char* src);
extern GLuint createProgram(const char* vtxSrc, const char* fragSrc);


#endif //NDKTEST_SHADER_H
