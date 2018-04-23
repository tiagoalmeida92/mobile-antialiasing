package com.talmeida.ndktest;

import android.os.Bundle;
import android.support.v4.content.ContextCompat;
import android.support.v7.app.AppCompatActivity;
import android.util.Log;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.util.ArrayList;
import java.util.List;

public class MainActivity extends AppCompatActivity {
    private static final String TAG = "MainActivity";

    private GLES3JNIView mView;
    private TextView mFpsCounter;
    private View mZoomIndicatorView;
    private View mZoomBackgroundView;
    private String mTechnique;
    private String mTechnique2;

    List<Byte> fpsData = new ArrayList<>(300);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        int algorithm = getIntent().getIntExtra("algorithm", 0);
        mTechnique = getResources().getStringArray(R.array.aa_techniques)[algorithm];
        int algorithm2 = getIntent().getIntExtra("algorithm2", 0);
        mTechnique2 = getResources().getStringArray(R.array.aa_techniques)[algorithm2];
        String model = getIntent().getStringExtra("model");
        boolean animate = getIntent().getBooleanExtra("animate", false);
        boolean showFps = getIntent().getBooleanExtra("showFps", false);
        FrameLayout frameLayout = new FrameLayout(this);
        mView = new GLES3JNIView(this, algorithm, algorithm2, model == null ? "sponza" : model, animate);
//        FrameLayout.LayoutParams layoutParams = new FrameLayout.LayoutParams(1280, 720);
//        mView.setLayoutParams(layoutParams);
        frameLayout.addView(mView);
        mZoomIndicatorView = new View(this);
        mZoomIndicatorView.setLayoutParams(new FrameLayout.LayoutParams(75, 75));
        mZoomIndicatorView.setBackgroundResource(R.color.zoomIndicator);
        if(algorithm != algorithm2) {
            mZoomBackgroundView = getLayoutInflater().inflate(R.layout.zoom_area, frameLayout);
            TextView tvTechnique1 = mZoomBackgroundView.findViewById(R.id.technique1);
            tvTechnique1.setText(mTechnique);
            TextView tvTechnique2 = mZoomBackgroundView.findViewById(R.id.technique2);
            tvTechnique2.setText(mTechnique2);
        }else{
            mZoomIndicatorView.setVisibility(View.GONE);
        }
        frameLayout.addView(mZoomIndicatorView);
        mFpsCounter = new TextView(this);
        mFpsCounter.setTextColor(ContextCompat.getColor(this, android.R.color.white));
        mFpsCounter.setPadding(50, 50, 0, 0);
        if(!showFps){
            mFpsCounter.setVisibility(View.GONE);
        }
//        mFpsCounter.setText("Loading 3D model...");
        frameLayout.addView(mFpsCounter);
        setContentView(frameLayout);
    }

    @Override
    protected void onPause() {
        super.onPause();
        mView.onPause();
        Log.d("MainActivity", "onPause");
    }

    @Override
    protected void onResume() {
        super.onResume();
        mView.onResume();
        Log.d("MainActivity", "onResume");
    }

    public void setFPS(final int fps) {
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                mFpsCounter.setText(fps + " FPS");
            }
        });
        fpsData.add((byte) fps);

    }

    public void setOverlay(float x, float y) {
        mZoomIndicatorView.setX(x - mZoomIndicatorView.getWidth() / 2);
        mZoomIndicatorView.setY(y - mZoomIndicatorView.getHeight() / 2);
    }

    @Override
    protected void onStop() {
        super.onStop();
        Log.d(TAG, "onStop");
        Log.d(TAG, fpsData.toString());
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        Log.d(TAG, "onDestroy");
    }

    @Override
    protected void onRestart() {
        super.onRestart();
        Log.d(TAG, "onRestart");
    }
}
