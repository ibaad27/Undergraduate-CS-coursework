/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: ExampleUnitTest.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Checks contact display formatting and ten-digit phone numbers.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import org.junit.Test;
import static org.junit.Assert.*;

public class ExampleUnitTest {
    /** A ten-digit value above Integer.MAX_VALUE must retain every digit. */
    @Test
    public void formatsLargePhoneNumberAndAllContactFields() {
        Contact contact = new Contact(42, "Anne", "O'Neil",
                "anne@example.com", 9876543210L);
        assertEquals("987-654-3210", contact.getFormattedPhone());
        assertEquals("Anne O'Neil\nanne@example.com\n987-654-3210", contact.toString());
    }

    /** Numeric storage must still display leading zeroes as ten digits. */
    @Test
    public void restoresLeadingZeroesForDisplay() {
        Contact contact = new Contact(1, "Alex", "Smith", "alex@example.com", 123456789L);
        assertEquals("012-345-6789", contact.getFormattedPhone());
        assertEquals("Alex Smith", contact.getFullName());
    }
}
