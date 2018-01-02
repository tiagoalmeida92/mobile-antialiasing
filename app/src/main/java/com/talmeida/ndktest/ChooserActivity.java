package com.talmeida.ndktest;

import android.content.Intent;
import android.support.v7.app.AppCompatActivity;
import android.os.Bundle;
import android.view.View;
import android.widget.ArrayAdapter;
import android.widget.Spinner;

public class ChooserActivity extends AppCompatActivity {

    Spinner spinner;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_chooser);
        spinner = findViewById(R.id.spinner);
        ArrayAdapter<CharSequence> adapter = ArrayAdapter.createFromResource(this,
                R.array.antialiasing_algorithms, android.R.layout.simple_spinner_item);
        // Specify the layout to use when the list of choices appears
        adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        // Apply the adapter to the spinner
        spinner.setAdapter(adapter);

        //int algorithm = getIntent().getIntExtra("algorithm", 0);
        //TODO
    }

    public void onButtonClick(View view) {
        int selected = spinner.getSelectedItemPosition();
        Intent intent = new Intent(this, MainActivity.class);
        intent.putExtra("algorithm", selected);
        startActivity(intent);
    }
}
