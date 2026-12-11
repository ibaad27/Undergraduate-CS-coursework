/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: UpdateActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Lists stored contacts and opens the selected contact for editing.
 *          Uses the instructor's dynamic ScrollView and button approach.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.content.Intent;
import android.os.Bundle;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.util.ArrayList;

public class UpdateActivity extends ContactsActivity {
    private LinearLayout contactChoices; // Scrollable container for contact-selection buttons.

    /** Connect the XML selection list and its Back button. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        showScreen(R.layout.activity_update, R.string.update_contact, true);
        contactChoices = findViewById(R.id.update_choices);
        findViewById(R.id.back_button).setOnClickListener(view -> finish());
    }

    /** Refresh choices after a contact has been edited. */
    @Override
    protected void onResume() {
        super.onResume();
        updateView();
    }

    /** Build one edit button per contact, with a useful message for an empty table. */
    private void updateView() {
        contactChoices.removeAllViews();
        ArrayList<Contact> contacts = dbManager.selectAll();
        if (contacts.isEmpty()) {
            TextView emptyMessage = new TextView(this);
            emptyMessage.setText(R.string.no_contacts);
            contactChoices.addView(emptyMessage);
        }
        // Associate each button with its contact's database key through the Intent.
        for (Contact contact : contacts) {
            Button contactButton = new Button(this);
            contactButton.setAllCaps(false);
            contactButton.setText(contact.toString());
            contactButton.setOnClickListener(view -> {
                Intent updateIntent = new Intent(this, InsertActivity.class);
                updateIntent.putExtra(InsertActivity.EXTRA_CONTACT_ID, contact.getId());
                startActivity(updateIntent);
            });
            contactChoices.addView(contactButton);
        }
    }
}
