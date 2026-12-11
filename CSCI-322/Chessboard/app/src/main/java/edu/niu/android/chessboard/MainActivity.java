/************************************************************************
 *
 * CSCI 322              Assignment 7              Fall 2026
 *
 * App Name: Chessboard
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 12/4/2026
 *
 * Purpose: Creates the chessboard Model and View and handles system bar spacing.
 *
 ************************************************************************/

package edu.niu.android.chessboard;

import android.os.Bundle;
import android.view.View;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.OnApplyWindowInsetsListener;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity
{
    /*
     * onCreate loads the orientation's layout and asks the Model to fill the View.
     * savedInstanceState contains state supplied when Android recreates this Activity.
     * The board always displays the same starting position after recreation.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        WindowCompat.enableEdgeToEdge(getWindow());
        setContentView(R.layout.activity_main);

        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main),
                new SystemBarHandler());

        Chessboard chessboard = new Chessboard();
        ChessboardView chessboardView = findViewById(R.id.chessboard);
        chessboard.displayBoard(chessboardView);
    }

    /*
     * SystemBarHandler keeps the board inside the usable screen area.
     */
    private static class SystemBarHandler implements OnApplyWindowInsetsListener
    {
        /*
         * onApplyWindowInsets applies system bar and display cutout padding to
         * rootView, then returns windowInsets for normal dispatch to child Views.
         */
        @Override
        public WindowInsetsCompat onApplyWindowInsets(View rootView,
                                                      WindowInsetsCompat windowInsets)
        {
            Insets safeArea = windowInsets.getInsets(
                    WindowInsetsCompat.Type.systemBars()
                            | WindowInsetsCompat.Type.displayCutout());
            rootView.setPadding(safeArea.left, safeArea.top,
                    safeArea.right, safeArea.bottom);
            return windowInsets;
        }
    }
}
