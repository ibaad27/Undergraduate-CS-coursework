/************************************************************************
 *
 * CSCI 322              Assignment 3              Fall 2026
 *
 * App Name: Addition App
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 9/25/2026
 *
 * Purpose: Controls the Addition App and displays the sum of two
 * positive integers entered by the user.
 *
 ************************************************************************/

package edu.niu.android.additionapp;

import android.os.Bundle;
import android.view.View;
import android.widget.EditText;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity
{
    private AdditionModel additionModel;

    /*
     * onCreate initializes the Addition App and its Model.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);

        additionModel = new AdditionModel(0, 0);

        setContentView(R.layout.activity_main);
    }

    /*
     * addNumbers retrieves the two user-entered integers, updates the
     * Model, calculates their sum, and displays the result.
     */
    public void addNumbers(View v)
    {
        EditText firstNumberEditText =
                (EditText) findViewById(R.id.first_number);

        EditText secondNumberEditText =
                (EditText) findViewById(R.id.second_number);

        TextView resultTextView =
                (TextView) findViewById(R.id.result_label);

        String firstNumberString =
                firstNumberEditText.getText().toString();

        String secondNumberString =
                secondNumberEditText.getText().toString();

        try
        {
            int firstNumber = Integer.parseInt(firstNumberString);
            int secondNumber = Integer.parseInt(secondNumberString);

            additionModel.setFirstNumber(firstNumber);
            additionModel.setSecondNumber(secondNumber);

            int sum = additionModel.getSum();

            resultTextView.setText(String.valueOf(sum));
        }
        catch (NumberFormatException nfe)
        {
            resultTextView.setText(R.string.result_text);
        }
    }
}