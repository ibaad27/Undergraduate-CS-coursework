/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: DeleteActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Lists contacts with radio buttons and deletes a confirmed selection.
 *          Adapted from the instructor's DeleteActivity example.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.database.sqlite.SQLiteException;
import android.os.Bundle;
import android.view.View;
import android.widget.RadioButton;
import android.widget.RadioGroup;
import android.widget.TextView;
import android.widget.Toast;

import androidx.appcompat.app.AlertDialog;

import java.util.ArrayList;

public class DeleteActivity extends ContactsActivity {
    private RadioGroup contactChoices; // Mutually exclusive contact selections.
    private TextView emptyMessage; // Feedback when no contacts remain.

    /** Connect the XML radio group and Back button. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        showScreen(R.layout.activity_delete, R.string.delete_contact, true);
        contactChoices = findViewById(R.id.delete_choices);
        emptyMessage = findViewById(R.id.empty_contacts);
        findViewById(R.id.back_button).setOnClickListener(view -> finish());
    }

    /** Retrieve current contacts whenever this selection screen is resumed. */
    @Override
    protected void onResume() {
        super.onResume();
        updateView();
    }

    /** Rebuild choices and show the empty state even when the final row is deleted. */
    private void updateView() {
        contactChoices.removeAllViews();
        ArrayList<Contact> contacts = dbManager.selectAll();
        emptyMessage.setVisibility(contacts.isEmpty() ? View.VISIBLE : View.GONE);
        // Keep View IDs separate from database keys; each listener retains its contact.
        for (Contact contact : contacts) {
            RadioButton choice = new RadioButton(this);
            choice.setId(View.generateViewId());
            choice.setText(contact.toString());
            choice.setPadding(0, 16, 0, 16);
            choice.setOnClickListener(view -> confirmDelete(contact));
            contactChoices.addView(choice);
        }
    }

    /** Identify the contact before deleting; Cancel leaves the database unchanged. */
    private void confirmDelete(Contact contact) {
        new AlertDialog.Builder(this)
                .setTitle(R.string.delete_contact)
                .setMessage(getString(R.string.confirm_delete, contact.getFullName(),
                        contact.getEmail()))
                .setPositiveButton(R.string.delete, (dialog, which) -> deleteContact(contact))
                .setNegativeButton(R.string.cancel, (dialog, which) -> contactChoices.clearCheck())
                .setOnCancelListener(dialog -> contactChoices.clearCheck())
                .show();
    }

    /** Delete by primary key, report the outcome, and refresh the visible choices. */
    private void deleteContact(Contact contact) {
        try {
            dbManager.deleteById(contact.getId());
            Toast.makeText(this, R.string.contact_deleted, Toast.LENGTH_SHORT).show();
            updateView();
        } catch (SQLiteException exception) {
            contactChoices.clearCheck();
            Toast.makeText(this, R.string.delete_failed, Toast.LENGTH_LONG).show();
        }
    }
}
