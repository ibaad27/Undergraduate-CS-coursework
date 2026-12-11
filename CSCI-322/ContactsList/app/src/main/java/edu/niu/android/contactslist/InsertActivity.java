/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: InsertActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Validates and saves contact information when adding or editing a contact.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.database.sqlite.SQLiteException;
import android.os.Bundle;
import android.util.Patterns;
import android.widget.Button;
import android.widget.EditText;
import android.widget.Toast;

public class InsertActivity extends ContactsActivity {
    public static final String EXTRA_CONTACT_ID = "edu.niu.android.contactslist.CONTACT_ID";
    private long contactId; // A negative key means the form is adding a contact.
    private EditText firstNameInput; // First-name field on the shared contact form.
    private EditText lastNameInput; // Last-name field on the shared contact form.
    private EditText emailInput; // Email field checked before saving.
    private EditText phoneInput; // Phone entry converted to a long after validation.

    /** Load the add form or prefill the selected contact for updating. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        contactId = getIntent().getLongExtra(EXTRA_CONTACT_ID, -1);
        showScreen(R.layout.activity_insert,
                contactId < 0 ? R.string.add_contact : R.string.update_contact, true);
        firstNameInput = findViewById(R.id.first_name_input);
        lastNameInput = findViewById(R.id.last_name_input);
        emailInput = findViewById(R.id.email_input);
        phoneInput = findViewById(R.id.phone_input);
        Button saveButton = findViewById(R.id.save_contact_button);
        saveButton.setText(contactId < 0 ? R.string.add_contact : R.string.save_changes);
        saveButton.setOnClickListener(view -> saveContact());
        findViewById(R.id.back_button).setOnClickListener(view -> finish());

        // Let Android restore unsaved EditText contents on recreation.
        if (contactId >= 0 && savedInstanceState == null) {
            Contact contact = dbManager.selectById(contactId);
            if (contact == null) {
                Toast.makeText(this, R.string.contact_missing, Toast.LENGTH_LONG).show();
                finish();
                return;
            }
            firstNameInput.setText(contact.getFirstName());
            lastNameInput.setText(contact.getLastName());
            emailInput.setText(contact.getEmail());
            phoneInput.setText(contact.getFormattedPhone());
        }
    }

    /** Validate all input before converting the phone to long and writing SQLite. */
    private void saveContact() {
        firstNameInput.setError(null);
        lastNameInput.setError(null);
        emailInput.setError(null);
        phoneInput.setError(null);
        String firstName = firstNameInput.getText().toString().trim();
        String lastName = lastNameInput.getText().toString().trim();
        String email = emailInput.getText().toString().trim();
        String phoneText = phoneInput.getText().toString().trim();

        // Require both names and a valid email before checking the phone.
        if (firstName.isEmpty()) {
            showInputError(firstNameInput, R.string.required_field);
            return;
        }
        if (lastName.isEmpty()) {
            showInputError(lastNameInput, R.string.required_field);
            return;
        }
        if (!Patterns.EMAIL_ADDRESS.matcher(email).matches()) {
            showInputError(emailInput, R.string.invalid_email);
            return;
        }

        // Accept common display separators but reject letters, extensions, and country codes.
        String phoneDigits = phoneText.replaceAll("[() .-]", "");
        if (!phoneDigits.matches("[0-9]{10}")) {
            showInputError(phoneInput, R.string.invalid_phone);
            return;
        }

        // Save a new row or update the row selected on the Update screen.
        long phoneNumber = Long.parseLong(phoneDigits);
        Contact contact = new Contact(contactId, firstName, lastName, email, phoneNumber);
        try {
            if (contactId < 0) {
                dbManager.insert(contact);
            } else {
                dbManager.updateById(contact);
            }
            Toast.makeText(this, contactId < 0 ? R.string.contact_added
                    : R.string.contact_updated, Toast.LENGTH_SHORT).show();
            finish();
        } catch (SQLiteException exception) {
            // Keep the user's input available so a failed write can be retried.
            Toast.makeText(this, R.string.save_failed, Toast.LENGTH_LONG).show();
        }
    }

    /** Mark the invalid field and move focus to it without discarding other input. */
    private void showInputError(EditText input, int messageId) {
        input.setError(getString(messageId));
        input.requestFocus();
    }
}
