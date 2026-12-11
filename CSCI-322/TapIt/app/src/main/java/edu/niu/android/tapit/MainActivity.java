/************************************************************************
 *
 * CSCI 322              Assignment 7              Fall 2026
 *
 * App Name: Tap It
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 12/4/2026
 *
 * Purpose: Detects taps inside a colored TextView, changes its background,
 *          and displays the accumulated number of taps.
 *
 ************************************************************************/

package edu.niu.android.tapit;

import android.content.res.Configuration;
import android.os.Bundle;
import android.view.GestureDetector;
import android.view.MotionEvent;
import android.view.View;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.OnApplyWindowInsetsListener;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity
{
    private static final String TAP_COUNT_KEY = "tapCount";
    private static final String BLUE_BACKGROUND_KEY = "blueBackground";

    private TextView colorTextView;
    private TextView countTextView;
    private GestureDetector detector;
    private long tapCount;
    private boolean blueBackground;

    /*
     * onCreate connects the two TextViews, restores any saved count and color,
     * and registers a gesture listener only on the colored TextView.
     * savedInstanceState contains the previous state when Android recreates the Activity.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        WindowCompat.enableEdgeToEdge(getWindow());
        setContentView(R.layout.activity_main);

        boolean lightTheme = (getResources().getConfiguration().uiMode
                & Configuration.UI_MODE_NIGHT_MASK) != Configuration.UI_MODE_NIGHT_YES;
        WindowCompat.getInsetsController(getWindow(), getWindow().getDecorView())
                .setAppearanceLightStatusBars(lightTheme);
        WindowCompat.getInsetsController(getWindow(), getWindow().getDecorView())
                .setAppearanceLightNavigationBars(lightTheme);

        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main),
                new SystemBarHandler());

        colorTextView = findViewById(R.id.color_text_view);
        countTextView = findViewById(R.id.count_text_view);

        if (savedInstanceState != null)
        {
            tapCount = savedInstanceState.getLong(TAP_COUNT_KEY);
            blueBackground = savedInstanceState.getBoolean(BLUE_BACKGROUND_KEY);
        }
        updateDisplay();

        TapHandler tapHandler = new TapHandler();
        detector = new GestureDetector(this, tapHandler);
        detector.setOnDoubleTapListener(tapHandler);
        colorTextView.setOnTouchListener(new ColorTouchHandler());
    }

    /*
     * onSaveInstanceState saves the accumulated tap count and current background
     * in outState so both values survive Activity recreation, including rotation.
     */
    @Override
    protected void onSaveInstanceState(Bundle outState)
    {
        outState.putLong(TAP_COUNT_KEY, tapCount);
        outState.putBoolean(BLUE_BACKGROUND_KEY, blueBackground);
        super.onSaveInstanceState(outState);
    }

    /*
     * updateDisplay applies the current red or blue background and formats the
     * accumulated physical tap count in the second TextView.
     */
    private void updateDisplay()
    {
        int backgroundColor = blueBackground ? R.color.tap_blue : R.color.tap_red;
        colorTextView.setBackgroundColor(getColor(backgroundColor));
        countTextView.setText(getString(R.string.tap_count, tapCount));
    }

    /*
     * isInsideColorView returns true when event's local coordinates fall within
     * the colored TextView, excluding gestures released beyond its edges.
     */
    private boolean isInsideColorView(MotionEvent event)
    {
        return event.getX() >= 0 && event.getX() < colorTextView.getWidth()
                && event.getY() >= 0 && event.getY() < colorTextView.getHeight();
    }

    /*
     * ColorTouchHandler forwards touch events from the colored TextView only.
     */
    private class ColorTouchHandler implements View.OnTouchListener
    {
        /*
         * onTouch sends event to the detector and returns true to retain the
         * gesture sequence. selectedView is the colored TextView that was touched.
         * performClick supplies the normal accessibility click notification.
         */
        @Override
        public boolean onTouch(View selectedView, MotionEvent event)
        {
            detector.onTouchEvent(event);
            if (event.getActionMasked() == MotionEvent.ACTION_UP
                    && isInsideColorView(event))
            {
                selectedView.performClick();
            }
            return true;
        }
    }

    /*
     * TapHandler distinguishes confirmed single taps from double taps, using
     * the SimpleOnGestureListener introduced in the chapter's Puzzle example.
     */
    private class TapHandler extends GestureDetector.SimpleOnGestureListener
    {
        /*
         * onDown accepts event's initial touch so the detector can recognize
         * the remaining events as a single tap or double tap.
         */
        @Override
        public boolean onDown(MotionEvent event)
        {
            return true;
        }

        /*
         * onSingleTapConfirmed counts one completed tap and sets the background
         * blue after the detector confirms event is not part of a double tap.
         */
        @Override
        public boolean onSingleTapConfirmed(MotionEvent event)
        {
            if (isInsideColorView(event))
            {
                tapCount++;
                blueBackground = true;
                updateDisplay();
            }
            return true;
        }

        /*
         * onDoubleTapEvent handles only the release of the second tap in event,
         * adds the two physical taps once, and sets the background back to red.
         * The DOWN and MOVE callbacks do not change the count or background.
         */
        @Override
        public boolean onDoubleTapEvent(MotionEvent event)
        {
            if (event.getActionMasked() == MotionEvent.ACTION_UP
                    && isInsideColorView(event))
            {
                tapCount += 2;
                blueBackground = false;
                updateDisplay();
            }
            return true;
        }
    }

    /*
     * SystemBarHandler keeps the two TextViews clear of the system bars.
     */
    private class SystemBarHandler implements OnApplyWindowInsetsListener
    {
        /*
         * onApplyWindowInsets applies the system bar sizes from windowInsets
         * to rootView and returns the insets for normal child View dispatch.
         */
        @Override
        public WindowInsetsCompat onApplyWindowInsets(View rootView,
                                                      WindowInsetsCompat windowInsets)
        {
            Insets systemBars = windowInsets.getInsets(WindowInsetsCompat.Type.systemBars());
            rootView.setPadding(systemBars.left, systemBars.top,
                    systemBars.right, systemBars.bottom);
            return windowInsets;
        }
    }
}
