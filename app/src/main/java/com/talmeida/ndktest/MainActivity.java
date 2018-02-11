package com.talmeida.ndktest;

import android.os.Bundle;
import android.support.v7.app.AppCompatActivity;
import android.util.Log;
import android.view.View;
import android.widget.TextView;

public class MainActivity extends AppCompatActivity {

    private GLES3JNIView mSurfaceView;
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
        setContentView(R.layout.main);
        mSurfaceView = findViewById(R.id.surfaceView);
        mSurfaceView.init(this, algorithm, model, animate);
        mZoomIndicatorView = findViewById(R.id.zoomIndicator);
        mFpsCounter = findViewById(R.id.fpsIndicator);
    }

    @Override
    protected void onPause() {
        super.onPause();
        mSurfaceView.onPause();
        Log.d("MainActivity", "onPause");
    }

    @Override
    protected void onResume() {
        super.onResume();
        mSurfaceView.onResume();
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
