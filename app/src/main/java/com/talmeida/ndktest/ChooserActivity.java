package com.talmeida.ndktest;

import android.app.ActivityManager;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ConfigurationInfo;
import android.os.Bundle;
import android.support.v7.app.AppCompatActivity;
import android.util.Log;
import android.view.View;
import android.widget.ArrayAdapter;
import android.widget.CheckBox;
import android.widget.CompoundButton;
import android.widget.Spinner;
import android.widget.Toast;

public class ChooserActivity extends AppCompatActivity {

    private Spinner spinnerAaTechnique;
    private Spinner spinnerAaTechnique2;
    private Spinner spinner3DModel;
    private CheckBox checkBoxAnimateScene;
    private CheckBox checkboxCompareTechniques;
    private CheckBox checkboxShowFps;


    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_chooser);

        final ActivityManager activityManager =
                (ActivityManager) getSystemService(Context.ACTIVITY_SERVICE);
        final ConfigurationInfo configurationInfo =
                activityManager.getDeviceConfigurationInfo();
        final boolean supportsEs3 = configurationInfo.reqGlEsVersion >= 0x30001;
        Log.d("ChooserActivity", "Higher than 3.1 " + supportsEs3 + " " + configurationInfo.reqGlEsVersion);

        spinnerAaTechnique = findViewById(R.id.spinnerAaTechnique);
        ArrayAdapter<CharSequence> adapter = ArrayAdapter.createFromResource(this,
                R.array.aa_techniques, android.R.layout.simple_spinner_item);
        // Specify the layout to use when the list of choices appears
        adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        // Apply the adapter to the spinner
        spinnerAaTechnique.setAdapter(adapter);

        spinnerAaTechnique2 = findViewById(R.id.spinnerAaTechnique2);
        spinnerAaTechnique2.setAdapter(adapter);

        spinner3DModel = findViewById(R.id.spinner3DModel);
        ArrayAdapter<CharSequence> adapterModels = ArrayAdapter.createFromResource(this,
                R.array.models_3d, android.R.layout.simple_spinner_item);
        // Specify the layout to use when the list of choices appears
        adapterModels.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        // Apply the adapter to the spinner
        spinner3DModel.setAdapter(adapterModels);

        if(getPackageName().contains("hairball")){
            Toast.makeText(this, "Hairball version - no texture model support", Toast.LENGTH_SHORT).show();
            spinner3DModel.setSelection(1);
        }


        checkBoxAnimateScene = findViewById(R.id.checkBox);
        checkboxCompareTechniques = findViewById(R.id.checkBox2);
        checkboxCompareTechniques.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
            @Override
            public void onCheckedChanged(CompoundButton compoundButton, boolean b) {
                if(b){
                    spinnerAaTechnique2.setVisibility(View.VISIBLE);
                }else{
                    spinnerAaTechnique2.setVisibility(View.INVISIBLE);
                }
            }
        });

        checkboxShowFps = findViewById(R.id.checkBox3);

        if(BuildConfig.DEBUG) {
            //spinnerAaTechnique.setSelection(6);
            //spinner3DModel.setSelection(1);
        }
    }

    public void onButtonClick(View view) {
        int selectedAaTechnique = spinnerAaTechnique.getSelectedItemPosition();
        Intent intent = new Intent(this, MainActivity.class);
        intent.putExtra("algorithm", selectedAaTechnique);
        intent.putExtra("algorithm2", checkboxCompareTechniques.isChecked() ? spinnerAaTechnique2.getSelectedItemPosition() : selectedAaTechnique);
        intent.putExtra("model", (String) spinner3DModel.getSelectedItem());
        intent.putExtra("animate", checkBoxAnimateScene.isChecked());
        intent.putExtra("showFps", checkboxShowFps.isChecked());
        startActivity(intent);
    }
}
