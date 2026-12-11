/************************************************************************
 *
 * CSCI 322              Assignment 3              Fall 2026
 *
 * App Name: Color App
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 9/25/2026
 *
 * Purpose: Controls the Color App user interface and updates the
 * displayed color when the user changes RGB values.
 *
 ************************************************************************/

package edu.niu.android.colorapp;

import android.graphics.Color;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.widget.EditText;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity
{
    private ColorModel colorModel;
    private EditText redEditText;
    private EditText greenEditText;
    private EditText blueEditText;
    private TextView colorPreview;
    private boolean updatingText = false;

    /*
     * onCreate initializes the Color App, its Model, UI components,
     * and text change event handling.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        colorModel = new ColorModel(0, 0, 0);

        redEditText = (EditText) findViewById(R.id.red_input);
        greenEditText = (EditText) findViewById(R.id.green_input);
        blueEditText = (EditText) findViewById(R.id.blue_input);
        colorPreview = (TextView) findViewById(R.id.color_preview);

        TextChangeHandler tch = new TextChangeHandler();

        redEditText.addTextChangedListener(tch);
        greenEditText.addTextChangedListener(tch);
        blueEditText.addTextChangedListener(tch);

        updateColor();
    }

    /*
     * updateColor reads the RGB values, updates the Model, corrects
     * invalid values, and changes the preview background color.
     */
    public void updateColor()
    {
        int red = getInputValue(redEditText);
        int green = getInputValue(greenEditText);
        int blue = getInputValue(blueEditText);

        colorModel.setRed(red);
        colorModel.setGreen(green);
        colorModel.setBlue(blue);

        updatingText = true;

        if (!redEditText.getText().toString().equals(String.valueOf(colorModel.getRed())))
            redEditText.setText(String.valueOf(colorModel.getRed()));

        if (!greenEditText.getText().toString().equals(String.valueOf(colorModel.getGreen())))
            greenEditText.setText(String.valueOf(colorModel.getGreen()));

        if (!blueEditText.getText().toString().equals(String.valueOf(colorModel.getBlue())))
            blueEditText.setText(String.valueOf(colorModel.getBlue()));

        updatingText = false;

        colorPreview.setBackgroundColor(
                Color.rgb(
                        colorModel.getRed(),
                        colorModel.getGreen(),
                        colorModel.getBlue()
                )
        );
    }

    /*
     * getInputValue retrieves and converts an EditText value to an integer.
     */
    private int getInputValue(EditText editText)
    {
        String value = editText.getText().toString();

        if (value.isEmpty() || value.equals("-"))
            return 0;

        try
        {
            return Integer.parseInt(value);
        }
        catch (NumberFormatException nfe)
        {
            return 0;
        }
    }

    private class TextChangeHandler implements TextWatcher
    {
        /*
         * afterTextChanged updates the color after the user changes text.
         */
        public void afterTextChanged(Editable e)
        {
            if (!updatingText)
                updateColor();
        }

        /*
         * beforeTextChanged is required by the TextWatcher interface.
         */
        public void beforeTextChanged(CharSequence s, int start, int count, int after)
        {
        }

        /*
         * onTextChanged is required by the TextWatcher interface.
         */
        public void onTextChanged(CharSequence s, int start, int before, int count)
        {
        }
    }
}