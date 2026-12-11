/* ***************************************************************
 *
 * CSCI 322 Assignment 4 Fall 2026
 *
 * App Name: Email Checker
 *
 * Class Name: EmailChecker.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/9/2026
 *
 * Purpose: Provides the Model for the Email Checker app and
 * determines whether an entered email is valid.
 *
 **************************************************************** */

package edu.niu.android.emailchecker;

public class EmailChecker
{
    public boolean isValid(String email)
    {
        int atIndex = email.indexOf("@");

        if (atIndex < 0)
            return false;

        int dotIndex = email.indexOf(".", atIndex);

        return dotIndex > atIndex;
    }
}