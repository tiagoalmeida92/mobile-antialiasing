package com.talmeida.ndktest;

import android.content.res.AssetManager;

public class GLES3JNILib {

     static {
          System.loadLibrary("gles3jni");
     }

     public static native void init(AssetManager assetManager, String publicCacheFolder, int aaTechnique, int mAaTechnique2, String mModel, boolean animate);
     public static native void resize(int width, int height);
     public static native void step();

    public static native void touch(float x, float y);
}
