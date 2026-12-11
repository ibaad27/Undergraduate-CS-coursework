/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: Contact.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Stores one contact and formats its phone number for display.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import java.util.Locale;

public class Contact {
    private final long id; // Database primary key
    private final String firstName; // Contact's given name.
    private final String lastName; // Contact's family name.
    private final String email; // Address used for email search and autocomplete.
    private final long phoneNumber; // Ten digits stored numerically.

    /** Construct a contact from validated input or a database row. */
    public Contact(long id, String firstName, String lastName, String email,
                   long phoneNumber) {
        this.id = id;
        this.firstName = firstName;
        this.lastName = lastName;
        this.email = email;
        this.phoneNumber = phoneNumber;
    }

    /** Return the unique database row identifier. */
    public long getId() {
        return id;
    }

    /** Return the contact's first name. */
    public String getFirstName() {
        return firstName;
    }

    /** Return the contact's last name. */
    public String getLastName() {
        return lastName;
    }

    /** Return the contact's email address. */
    public String getEmail() {
        return email;
    }

    /** Return the numeric phone value for SQLite storage. */
    public long getPhoneNumber() {
        return phoneNumber;
    }

    /** Restore ten digits, including leading zeroes, and add display hyphens. */
    public String getFormattedPhone() {
        String digits = String.format(Locale.US, "%010d", phoneNumber);
        return digits.substring(0, 3) + "-" + digits.substring(3, 6)
                + "-" + digits.substring(6);
    }

    /** Return the full name used in email search results. */
    public String getFullName() {
        return firstName + " " + lastName;
    }

    /** Show all four contact fields without exposing the primary key. */
    @Override
    public String toString() {
        return getFullName() + "\n" + email + "\n" + getFormattedPhone();
    }
}
