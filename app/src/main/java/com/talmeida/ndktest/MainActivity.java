package com.talmeida.ndktest;

import android.os.Bundle;
import android.support.v7.app.AppCompatActivity;
import android.util.Log;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.TextView;

public class MainActivity extends AppCompatActivity {

    private GLES3JNIView mView;
    private TextView mFpsCounter;
    private View mZoomIndicatorView;
    private String mTechnique;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        int algorithm = getIntent().getIntExtra("algorithm", 0);
        mTechnique = getResources().getStringArray(R.array.aa_techniques)[algorithm];
        String model = getIntent().getStringExtra("model");
        boolean animate = getIntent().getBooleanExtra("animate", false);
        FrameLayout frameLayout = new FrameLayout(this);
        mView = new GLES3JNIView(this, algorithm, model == null ? "sponza" : model, animate);
//        ViewGroup.LayoutParams layoutParams = new FrameLayout.LayoutParams(8, 5);
//        mView.setLayoutParams(layoutParams);
        frameLayout.addView(mView);
        mZoomIndicatorView = new View(this);
        ViewGroup.LayoutParams layoutParams = new FrameLayout.LayoutParams(100, 100);
        mZoomIndicatorView.setLayoutParams(layoutParams);
        mZoomIndicatorView.setBackgroundResource(R.color.zoomIndicator);
        frameLayout.addView(mZoomIndicatorView);
        mFpsCounter = new TextView(this);
        mFpsCounter.setPadding(50, 50, 0, 0);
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
                mFpsCounter.setText(mTechnique + " - " + fps + " FPS");
            }
        });

    }

    public void setOverlay(float x, float y) {
        mZoomIndicatorView.setX(x - mZoomIndicatorView.getWidth() / 2);
        mZoomIndicatorView.setY(y - mZoomIndicatorView.getHeight() / 2);
    }
}
