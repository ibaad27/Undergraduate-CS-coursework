/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Displays all contacts, searches by email, and opens contact editing screens.
 *          Based on the instructor's Music Store examples, versions 1-6.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.content.Intent;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.view.Menu;
import android.view.MenuItem;
import android.view.inputmethod.EditorInfo;
import android.widget.ArrayAdapter;
import android.widget.AutoCompleteTextView;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.util.ArrayList;

public class MainActivity extends ContactsActivity {
    private AutoCompleteTextView emailSearchInput; // Email entry with saved-address suggestions.
    private TextView searchResult; // Matching names or search feedback.
    private LinearLayout contactList; // Contact rows inside the XML ScrollView.

    /** Connect the XML widgets and the email search event handlers. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        showScreen(R.layout.activity_main, R.string.app_name, false);
        emailSearchInput = findViewById(R.id.email_search_input);
        searchResult = findViewById(R.id.search_result);
        contactList = findViewById(R.id.contact_list);
        emailSearchInput.setThreshold(1);
        findViewById(R.id.search_button).setOnClickListener(view -> searchByEmail());
        emailSearchInput.setOnItemClickListener((parent, view, position, id) -> searchByEmail());
        emailSearchInput.setOnEditorActionListener((view, actionId, event) -> {
            if (actionId == EditorInfo.IME_ACTION_SEARCH) {
                searchByEmail();
                return true;
            }
            return false;
        });

        // Clear an old result whenever its query changes.
        emailSearchInput.addTextChangedListener(new TextWatcher() {
            /** No work is needed before the search text changes. */
            @Override
            public void beforeTextChanged(CharSequence text, int start, int count, int after) {
            }

            /** Remove names that belong to the previous search query. */
            @Override
            public void onTextChanged(CharSequence text, int start, int before, int count) {
                searchResult.setText("");
            }

            /** Suggestions are filtered by the AutoCompleteTextView adapter. */
            @Override
            public void afterTextChanged(Editable text) {
            }
        });
    }

    /** Reload the list and suggestions after any database editing activity. */
    @Override
    protected void onResume() {
        super.onResume();
        updateView();
    }

    /** Rebuild the scrollable list, including the state after the last deletion. */
    private void updateView() {
        contactList.removeAllViews();
        ArrayList<Contact> contacts = dbManager.selectAll();
        if (contacts.isEmpty()) {
            TextView emptyMessage = new TextView(this);
            emptyMessage.setText(R.string.no_contacts);
            contactList.addView(emptyMessage);
        } else {
            for (Contact contact : contacts) {
                TextView contactRow = (TextView) getLayoutInflater().inflate(
                        R.layout.contact_row, contactList, false);
                contactRow.setText(contact.toString());
                contactList.addView(contactRow);
            }
        }

        // Read suggestions from SQLite again so updates and deletions take effect.
        emailSearchInput.setAdapter(new ArrayAdapter<>(this,
                android.R.layout.simple_dropdown_item_1line, dbManager.selectEmails()));
        if (!emailSearchInput.getText().toString().trim().isEmpty()) {
            searchByEmail();
        }
    }

    /** Show first and last names for exact email matches, or a clear failure message. */
    private void searchByEmail() {
        String email = emailSearchInput.getText().toString().trim();
        emailSearchInput.dismissDropDown();
        if (email.isEmpty()) {
            searchResult.setText(R.string.enter_search_email);
            return;
        }
        ArrayList<Contact> matches = dbManager.selectByEmail(email);
        if (matches.isEmpty()) {
            searchResult.setText(R.string.no_email_match);
        } else {
            StringBuilder names = new StringBuilder();
            for (Contact contact : matches) {
                if (names.length() > 0) {
                    names.append("\n");
                }
                names.append(contact.getFullName());
            }
            searchResult.setText(getString(R.string.search_found, names.toString()));
        }
    }

    /** Inflate the same three CRUD menu choices used in the supplied examples. */
    @Override
    public boolean onCreateOptionsMenu(Menu menu) {
        getMenuInflater().inflate(R.menu.menu_main, menu);
        return true;
    }

    /** Start the appropriate activity using an explicit Intent. */
    @Override
    public boolean onOptionsItemSelected(MenuItem item) {
        int itemId = item.getItemId();
        if (itemId == R.id.action_add) {
            startActivity(new Intent(this, InsertActivity.class));
        } else if (itemId == R.id.action_update) {
            startActivity(new Intent(this, UpdateActivity.class));
        } else if (itemId == R.id.action_delete) {
            startActivity(new Intent(this, DeleteActivity.class));
        } else {
            return super.onOptionsItemSelected(item);
        }
        return true;
    }
}
