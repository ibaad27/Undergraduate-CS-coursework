/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Password Validator
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Controls the Password Validator app and communicates between the
 * Model and the View.
 *
 **************************************************************** */

package edu.niu.android.passwordvalidator;

import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;

import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity
{
    private PasswordValidator passwordValidator;
    private PasswordValidatorView passwordValidatorView;

    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);

        passwordValidator = new PasswordValidator();

        passwordValidatorView = new PasswordValidatorView(this);

        TextChangeHandler tch = new TextChangeHandler();
        passwordValidatorView.getPasswordEditText().addTextChangedListener(tch);

        setContentView(passwordValidatorView);
    }

    private class TextChangeHandler implements TextWatcher
    {
        public void beforeTextChanged(CharSequence s, int start,
                                      int count, int after)
        {
        }

        public void onTextChanged(CharSequence s, int start,
                                  int before, int count)
        {
        }

        public void afterTextChanged(Editable e)
        {
            String password = passwordValidatorView.getPassword();

            if (passwordValidator.isStrong(password))
                passwordValidatorView.setResult("STRONG");
            else
                passwordValidatorView.setResult("WEAK");
        }
    }
}