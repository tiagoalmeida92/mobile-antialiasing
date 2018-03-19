package com.talmeida.ndktest;

import android.content.Context;
import android.opengl.GLSurfaceView;
import android.util.AttributeSet;
import android.util.Log;
import android.view.MotionEvent;
import android.view.View;

import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

class GLES3JNIView extends GLSurfaceView implements View.OnTouchListener {

    public static final int MSAA = 2;

    private boolean mAnimate;
    private String mModel;
    private int mAaTechnique = 0;
    private int mAaTechnique2 = 0;

    private MainActivity mContext;

    public GLES3JNIView(Context context) {
        super(context);
        init(context);
    }

    public GLES3JNIView(Context context, AttributeSet attrs) {
        super(context, attrs);
        init(context);
    }

    public GLES3JNIView(MainActivity context, int algorithm, int algorithm2, String model, boolean animate) {
        super(context);
        mAaTechnique = algorithm;
        mAaTechnique2 = algorithm2;
        mModel = model;
        mAnimate = animate;
        init(context);
    }

    private void init(Context context) {
        mContext = (MainActivity) context;

//        if(mAaTechnique == MSAA) {
//            setEGLConfigChooser(new MultisampleConfigChooser());
//        }else{
            setEGLConfigChooser(8, 8, 8, 8, 16, 0);
//        }

        setEGLContextClientVersion(3); //OpenGL 3.0+
        setRenderer(new Renderer());
//        if(!mAnimate) {
//            setRenderMode(RENDERMODE_WHEN_DIRTY); //Renders only once, might not be ideal for some cases (can use requestRender())
//        }
        setPreserveEGLContextOnPause(true);
        setOnTouchListener(this);
    }

    @Override
    protected void onMeasure(int widthMeasureSpec, int heightMeasureSpec) {
        super.onMeasure(widthMeasureSpec, heightMeasureSpec);
        //setMeasuredDimension(230, 200);
    }

    @Override
    public boolean onTouch(View view, MotionEvent e) {
        float x = e.getX();
        float y = e.getY();

        switch (e.getAction()) {
            //case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_MOVE:
                mContext.setOverlay(x, y);
                GLES3JNILib.touch(x, y);
        }

        return true;
    }

    private class Renderer implements GLSurfaceView.Renderer {
        public void onSurfaceCreated(GL10 gl, EGLConfig config) {
            String pathToInternalDir = mContext.getFilesDir().getAbsolutePath();
            GLES3JNILib.init(mContext.getAssets(), pathToInternalDir, mAaTechnique, mAaTechnique2, mModel, mAnimate);
        }

        public void onSurfaceChanged(GL10 gl, int width, int height) {
              GLES3JNILib.resize(width, height);
        }

        public void onDrawFrame(GL10 gl) {
            GLES3JNILib.step();
            logFrame();
        }

        long startTime = System.nanoTime();
        int frames = 0;

        public void logFrame() {
            frames++;
            if(System.nanoTime() - startTime >= 1000000000) {
                //Log.d("FPSCounter", "fps: " + frames);
                mContext.setFPS(frames);
                frames = 0;
                startTime = System.nanoTime();
            }
        }

    }

}
