/************************************************************************
 *
 * CSCI 322              Assignment 6              Fall 2026
 *
 * App Name: Contacts List
 *
 * Class Name: ExampleInstrumentedTest.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 11/13/2026
 *
 * Purpose: Verifies that instrumentation targets the correct Contacts List app.
 *
 ************************************************************************/

package edu.niu.android.contactslist;

import android.content.Context;

import androidx.test.platform.app.InstrumentationRegistry;
import androidx.test.ext.junit.runners.AndroidJUnit4;

import org.junit.Test;
import org.junit.runner.RunWith;

import static org.junit.Assert.*;

/**
 * Instrumented test, which will execute on an Android device.
 *
 * @see <a href="http://d.android.com/tools/testing">Testing documentation</a>
 */
@RunWith(AndroidJUnit4.class)
public class ExampleInstrumentedTest {
    /** Confirm the test runner is connected to this application's package. */
    @Test
    public void useAppContext() {
        // Context of the app under test.
        Context appContext = InstrumentationRegistry.getInstrumentation().getTargetContext();
        assertEquals("edu.niu.android.contactslist", appContext.getPackageName());
    }
}