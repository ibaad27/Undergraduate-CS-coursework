/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Password Validator
 *
 * Class Name: PasswordValidatorView.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Creates and manages the user interface for the Password Validator app.
 *
 **************************************************************** */

package edu.niu.android.passwordvalidator;

import android.content.Context;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.EditText;
import android.widget.GridLayout;
import android.widget.TextView;

public class PasswordValidatorView extends GridLayout
{
    private EditText password;
    private TextView result;

    public PasswordValidatorView(Context context)
    {
        super(context);

        setTranslationY(340f);

        setColumnCount(1);
        setRowCount(2);

        password = new EditText(context);
        password.setHint("Enter password");
        password.setTextSize(24);
        password.setGravity(Gravity.CENTER);
        password.setBackgroundColor(Color.LTGRAY);
        addView(password);

        result = new TextView(context);
        result.setText("WEAK");
        result.setTextSize(28);
        result.setGravity(Gravity.CENTER);
        result.setTextColor(Color.BLACK);
        result.setBackgroundColor(Color.YELLOW);
        addView(result);
    }

    public EditText getPasswordEditText()
    {
        return password;
    }

    public String getPassword()
    {
        return password.getText().toString();
    }

    public void setResult(String text)
    {
        result.setText(text);
    }
}