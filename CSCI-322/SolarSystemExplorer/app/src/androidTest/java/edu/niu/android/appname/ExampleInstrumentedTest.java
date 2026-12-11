/************************************************************************
 *
 * Class Name: ExampleInstrumentedTest.java
 *
 * Purpose: Checks the installed app's package using the template device test.
 *
 ************************************************************************/

package edu.niu.android.appname;

import android.content.Context;

import androidx.test.platform.app.InstrumentationRegistry;
import androidx.test.ext.junit.runners.AndroidJUnit4;

import org.junit.Test;
import org.junit.runner.RunWith;

import static org.junit.Assert.assertEquals;

@RunWith(AndroidJUnit4.class)
public class ExampleInstrumentedTest
{
    /*
     * useAppContext checks that the test is attached to the expected app package.
     * This test requires an emulator or connected Android device.
     */
    @Test
    public void useAppContext()
    {
        Context appContext = InstrumentationRegistry.getInstrumentation().getTargetContext();
        assertEquals("edu.niu.android.appname", appContext.getPackageName());
    }
}
