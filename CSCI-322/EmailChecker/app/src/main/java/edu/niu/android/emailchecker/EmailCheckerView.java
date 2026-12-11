/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Email Checker
 *
 * Class Name: EmailCheckerView.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Creates and manages the user interface for the Email Checker app.
 *
 **************************************************************** */

package edu.niu.android.emailchecker;

import android.content.Context;
import android.graphics.Color;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.GridLayout;
import android.widget.TextView;

public class EmailCheckerView extends GridLayout
{
    private EditText email;
    private TextView result;
    private Button check;

    public EmailCheckerView(Context context, OnClickListener listener)
    {
        super(context);

        setTranslationY(340f);
        setColumnCount(1);
        setRowCount(3);

        email = new EditText(context);
        email.setHint("Enter email");
        email.setTextSize(24);
        email.setGravity(Gravity.CENTER);
        email.setBackgroundColor(Color.LTGRAY);
        addView(email);

        result = new TextView(context);
        result.setText(" ");
        result.setTextSize(28);
        result.setGravity(Gravity.CENTER);
        result.setTextColor(Color.BLACK);
        result.setBackgroundColor(Color.YELLOW);
        addView(result);

        check = new Button(context);
        check.setText("CHECK");
        check.setOnClickListener(listener);
        addView(check);
    }

    public String getEmail()
    {
        return email.getText().toString();
    }

    public void setResult(String text)
    {
        result.setText(text);
    }
}