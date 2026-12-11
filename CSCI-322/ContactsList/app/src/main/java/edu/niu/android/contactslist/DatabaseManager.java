/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: DatabaseManager.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Creates the SQLite database and adds, updates, deletes, and finds contacts.
 *          Adapted from the instructor's Music Store DatabaseManager example.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.content.Context;
import android.database.Cursor;
import android.database.sqlite.SQLiteDatabase;
import android.database.sqlite.SQLiteOpenHelper;

import java.util.ArrayList;

public class DatabaseManager extends SQLiteOpenHelper {
    private static final String DATABASE_NAME = "contacts.db";
    private static final int DATABASE_VERSION = 1;
    private static final String TABLE_CONTACT = "contacts";
    private static final String CONTACT_COLUMNS =
            "_id, first_name, last_name, email, phone_number";
    private static final String NAME_ORDER =
            "last_name COLLATE NOCASE, first_name COLLATE NOCASE, _id";

    /** Open the app's private database using the instructor's helper pattern. */
    public DatabaseManager(Context context) {
        this(context, DATABASE_NAME);
    }

    /** Initialize the SQLite helper with the specified database filename. */
    DatabaseManager(Context context, String databaseName) {
        super(context, databaseName, null, DATABASE_VERSION);
    }

    /** Create a primary key, three text columns, and a 64-bit integer phone. */
    @Override
    public void onCreate(SQLiteDatabase db) {
        db.execSQL("CREATE TABLE " + TABLE_CONTACT + " ("
                + "_id INTEGER PRIMARY KEY AUTOINCREMENT, "
                + "first_name TEXT NOT NULL, last_name TEXT NOT NULL, "
                + "email TEXT NOT NULL COLLATE NOCASE, "
                + "phone_number INTEGER NOT NULL "
                + "CHECK(phone_number >= 0 AND phone_number <= 9999999999))");
    }

    /** Preserve existing contacts if an unsupported future migration is requested. */
    @Override
    public void onUpgrade(SQLiteDatabase db, int oldVersion, int newVersion) {
        throw new IllegalStateException("A database migration must be supplied.");
    }

    /** Insert all four fields; bound values preserve apostrophes and numeric types. */
    public void insert(Contact contact) {
        getWritableDatabase().execSQL("INSERT INTO " + TABLE_CONTACT
                + " (first_name, last_name, email, phone_number) VALUES (?, ?, ?, ?)",
                new Object[]{contact.getFirstName(), contact.getLastName(),
                        contact.getEmail(), contact.getPhoneNumber()});
    }

    /** Update the selected row by its key, keeping the key unchanged. */
    public void updateById(Contact contact) {
        getWritableDatabase().execSQL("UPDATE " + TABLE_CONTACT
                + " SET first_name = ?, last_name = ?, email = ?, phone_number = ?"
                + " WHERE _id = ?", new Object[]{contact.getFirstName(),
                contact.getLastName(), contact.getEmail(), contact.getPhoneNumber(),
                contact.getId()});
    }

    /** Delete only the row identified by the selected contact's primary key. */
    public void deleteById(long id) {
        getWritableDatabase().execSQL("DELETE FROM " + TABLE_CONTACT + " WHERE _id = ?",
                new Object[]{id});
    }

    /** Return one contact, or null if it was removed before the editor opened. */
    public Contact selectById(long id) {
        try (Cursor cursor = getReadableDatabase().rawQuery(
                "SELECT " + CONTACT_COLUMNS + " FROM " + TABLE_CONTACT + " WHERE _id = ?",
                new String[]{Long.toString(id)})) {
            return cursor.moveToFirst() ? readContact(cursor) : null;
        }
    }

    /** Return every contact sorted by last name, first name, and then row key. */
    public ArrayList<Contact> selectAll() {
        ArrayList<Contact> contacts = new ArrayList<>();
        try (Cursor cursor = getReadableDatabase().rawQuery(
                "SELECT " + CONTACT_COLUMNS + " FROM " + TABLE_CONTACT
                        + " ORDER BY " + NAME_ORDER, null)) {
            while (cursor.moveToNext()) {
                contacts.add(readContact(cursor));
            }
        }
        return contacts;
    }

    /** Find all exact email matches, ignoring case; shared emails remain valid. */
    public ArrayList<Contact> selectByEmail(String email) {
        ArrayList<Contact> contacts = new ArrayList<>();
        try (Cursor cursor = getReadableDatabase().rawQuery(
                "SELECT " + CONTACT_COLUMNS + " FROM " + TABLE_CONTACT
                        + " WHERE email = ? COLLATE NOCASE ORDER BY " + NAME_ORDER,
                new String[]{email.trim()})) {
            while (cursor.moveToNext()) {
                contacts.add(readContact(cursor));
            }
        }
        return contacts;
    }

    /** Retrieve current, distinct email addresses for AutoCompleteTextView. */
    public ArrayList<String> selectEmails() {
        ArrayList<String> emails = new ArrayList<>();
        try (Cursor cursor = getReadableDatabase().rawQuery(
                "SELECT DISTINCT email FROM " + TABLE_CONTACT
                        + " ORDER BY email COLLATE NOCASE", null)) {
            while (cursor.moveToNext()) {
                emails.add(cursor.getString(0));
            }
        }
        return emails;
    }

    /** Convert the explicitly ordered query columns into one Java model object. */
    private Contact readContact(Cursor cursor) {
        return new Contact(cursor.getLong(0), cursor.getString(1), cursor.getString(2),
                cursor.getString(3), cursor.getLong(4));
    }
}
