package com.talmeida.ndktest;

import android.os.Bundle;
import android.support.v7.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    private GLES3JNIView mView;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        int algorithm = getIntent().getIntExtra("algorithm", 0);
        String model = getIntent().getStringExtra("model");
        boolean animate = getIntent().getBooleanExtra("animate", true);
        mView = new GLES3JNIView(getApplication(), algorithm, model, animate);
        setContentView(mView);
    }

    @Override
    protected void onResume() {
        super.onResume();
        mView.onResume();
    }

    @Override
    protected void onPause() {
        super.onPause();
        mView.onPause();
    }

}
