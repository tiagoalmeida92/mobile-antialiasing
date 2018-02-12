#include "NativeActivity.h"
#include "Renderer.h"

static Renderer *renderer = NULL;
MyJNIHelper *gHelperObject = NULL;

extern "C" {
JNIEXPORT void JNICALL Java_com_talmeida_ndktest_GLES3JNILib_init(JNIEnv *env, jobject obj, jobject assetManager, jstring pathToInternalDir, jint algorithm, jint algorithm2, jstring model, jboolean animate);
JNIEXPORT void JNICALL Java_com_talmeida_ndktest_GLES3JNILib_resize(JNIEnv *env, jobject obj, jint width, jint height);
JNIEXPORT void JNICALL Java_com_talmeida_ndktest_GLES3JNILib_step(JNIEnv *env, jobject obj);
JNIEXPORT void JNICALL Java_com_talmeida_ndktest_GLES3JNILib_touch(JNIEnv *env, jclass type, jfloat x, jfloat y);
};

JNIEXPORT void JNICALL
Java_com_talmeida_ndktest_GLES3JNILib_init(JNIEnv *env, jobject obj, jobject assetManager, jstring pathToInternalDir, jint aaTechnique, jint aaTechnique2, jstring model, jboolean animate) {

    if (renderer) {
        delete renderer;
        renderer = NULL;
    }
    const char *path = env->GetStringUTFChars(pathToInternalDir, NULL);
    LOGV("%s", path);

    gHelperObject = new MyJNIHelper(env, assetManager, pathToInternalDir);

    LOGV("init called\nInfo:");
    printGlString("Version", GL_VERSION);
    printGlString("Vendor", GL_VENDOR);
    printGlString("Renderer", GL_RENDERER);
    printGlString("Extensions", GL_EXTENSIONS);

    const char *versionStr = (const char *) glGetString(GL_VERSION);
    if (strstr(versionStr, "OpenGL ES 3.")) {
        const char *modelStr = env->GetStringUTFChars(model, NULL);
        RendererOptions options;
        options.aaTechnique = aaTechnique;
        options.aaTechnique2 = aaTechnique2;
        options.model = std::string(modelStr);
        options.movingCamera = animate;
        renderer = createRenderer(options);
        env->ReleaseStringUTFChars(model, modelStr);
    } else {
        LOGE("Unsupported OpenGL ES version");
    }

}

JNIEXPORT void JNICALL
Java_com_talmeida_ndktest_GLES3JNILib_resize(JNIEnv *env, jobject obj, jint width, jint height) {
    LOGV("resize");
    renderer->resize(width, height);
}

JNIEXPORT void JNICALL
Java_com_talmeida_ndktest_GLES3JNILib_step(JNIEnv *env, jobject obj) {
    renderer->render();
}


extern "C"
JNIEXPORT void JNICALL
Java_com_talmeida_ndktest_GLES3JNILib_touch(JNIEnv *env, jclass type, jfloat x, jfloat y) {
    renderer->zoom(x, y);
}