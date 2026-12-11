/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: ContactsActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Shares database access, toolbar setup, and system inset handling.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.os.Bundle;
import androidx.appcompat.app.AppCompatActivity;
import androidx.appcompat.widget.Toolbar;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowCompat;
import androidx.core.view.WindowInsetsCompat;

public abstract class ContactsActivity extends AppCompatActivity {
    protected DatabaseManager dbManager; // Each activity owns and closes its helper.

    /** Create the SQLite helper before the concrete activity displays its Views. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        dbManager = new DatabaseManager(this);
    }

    /** Inflate XML and keep the toolbar, content, and keyboard within usable space. */
    protected void showScreen(int layoutId, int titleId, boolean showUp) {
        WindowCompat.enableEdgeToEdge(getWindow());
        setContentView(layoutId);
        Toolbar toolbar = findViewById(R.id.contacts_toolbar);
        setSupportActionBar(toolbar);
        if (getSupportActionBar() != null) {
            getSupportActionBar().setTitle(titleId);
            getSupportActionBar().setDisplayHomeAsUpEnabled(showUp);
        }

        // The root owns insets once, including IME space on the editing screen.
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.screen_root),
                (view, windowInsets) -> {
                    Insets safeArea = windowInsets.getInsets(
                            WindowInsetsCompat.Type.systemBars()
                                    | WindowInsetsCompat.Type.displayCutout()
                                    | WindowInsetsCompat.Type.ime());
                    view.setPadding(safeArea.left, safeArea.top,
                            safeArea.right, safeArea.bottom);
                    return windowInsets;
                });
        ViewCompat.requestApplyInsets(findViewById(R.id.screen_root));
    }

    /** Return to the previous activity when the toolbar's Up arrow is pressed. */
    @Override
    public boolean onSupportNavigateUp() {
        finish();
        return true;
    }

    /** Release this activity's database connection when the activity is destroyed. */
    @Override
    protected void onDestroy() {
        dbManager.close();
        super.onDestroy();
    }
}
