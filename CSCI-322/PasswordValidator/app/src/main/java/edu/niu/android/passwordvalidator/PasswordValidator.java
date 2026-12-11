/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Password Validator
 *
 * Class Name: PasswordValidator.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Provides the Model for the Password Validator app and determines
 * whether a password is weak or strong.
 *
 **************************************************************** */

package edu.niu.android.passwordvalidator;

public class PasswordValidator
{
    public boolean isStrong(String password)
    {
        return password.length() >= 9;
    }
}