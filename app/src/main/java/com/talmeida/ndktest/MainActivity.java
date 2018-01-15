package com.talmeida.ndktest;

import android.os.Bundle;
import android.support.v4.content.ContextCompat;
import android.support.v7.app.AppCompatActivity;
import android.widget.FrameLayout;
import android.widget.TextView;

public class MainActivity extends AppCompatActivity {

    private GLES3JNIView mView;
    private TextView mFpsCounter;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        int algorithm = getIntent().getIntExtra("algorithm", 0);
        String model = getIntent().getStringExtra("model");
        boolean animate = getIntent().getBooleanExtra("animate", true);
        FrameLayout frameLayout = new FrameLayout(this);
        mView = new GLES3JNIView(this, algorithm, model == null ? "sponza" : model, animate);
        frameLayout.addView(mView);
        mFpsCounter = new TextView(this);
        mFpsCounter.setPadding(50, 50, 0, 0);
//        mFpsCounter.setText("Loading 3D model...");
        frameLayout.addView(mFpsCounter);
        frameLayout.setBackgroundColor(ContextCompat.getColor(this, android.R.color.white));
        setContentView(frameLayout);
    }

    @Override
    protected void onPause() {
        super.onPause();
        mView.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        mView.onResume();
    }

    public void setFPS(final int fps) {
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                mFpsCounter.setText(fps + " FPS");
            }
        });

    }

}
