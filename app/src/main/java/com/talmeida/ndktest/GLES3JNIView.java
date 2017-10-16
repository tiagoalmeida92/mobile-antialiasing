package com.talmeida.ndktest;

import android.content.Context;
import android.opengl.GLES10;
import android.opengl.GLSurfaceView;

import javax.microedition.khronos.egl.EGL10;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.egl.EGLDisplay;
import javax.microedition.khronos.opengles.GL10;

class GLES3JNIView extends GLSurfaceView {

    private static final boolean MSAA = false;

    private final Context mContext;

    public GLES3JNIView(Context context) {
        super(context);
        mContext = context;

        if(MSAA) {
            setEGLConfigChooser(new MultisampleConfigChooser());
        }else{
            setEGLConfigChooser(8, 8, 8, 0, 16, 0);
        }
        setEGLContextClientVersion(3); //OpenGL 3.0+
        setRenderer(new Renderer());
        setRenderMode(RENDERMODE_WHEN_DIRTY); //Renders only once, might not be ideal for some cases (can use requestRender())
    }

    private class Renderer implements GLSurfaceView.Renderer {
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            String pathToInternalDir = mContext.getFilesDir().getAbsolutePath();
            GLES3JNILib.init(mContext.getAssets(), pathToInternalDir);
        }

        public void onSurfaceChanged(GL10 gl, int width, int height) {
              GLES3JNILib.resize(width, height);
        }

        public void onDrawFrame(GL10 gl) {
            GLES3JNILib.step();
        }

    }

}
