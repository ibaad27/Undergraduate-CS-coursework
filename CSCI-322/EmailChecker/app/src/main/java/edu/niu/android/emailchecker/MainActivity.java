/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Email Checker
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Controls the Email Checker app and communicates between the
 * Model and the View.
 *
 **************************************************************** */

package edu.niu.android.emailchecker;

import android.os.Bundle;
import android.view.View;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity
{
    private EmailChecker emailChecker;
    private EmailCheckerView emailCheckerView;

    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);

        emailChecker = new EmailChecker();

        ButtonHandler bh = new ButtonHandler();

        emailCheckerView = new EmailCheckerView(this, bh);

        setContentView(emailCheckerView);
    }

    private class ButtonHandler implements View.OnClickListener
    {
        public void onClick(View v)
        {
            String email = emailCheckerView.getEmail();

            if (emailChecker.isValid(email))
                emailCheckerView.setResult("VALID");
            else
                emailCheckerView.setResult("INVALID");
        }
    }
}