/************************************************************************
 *
 * CSCI 322            Assignment 2              Fall 2026
 *
 * App Name: ConstraintLayout Exercise
 *
 * Class Name: MainActivity.java
 *
 * Developer: SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 9/11/2026
 *
 * Purpose: Displays a responsive ConstraintLayout containing a
 * Samsung Galaxy S6 image, title, and navigation buttons.
 *
 ************************************************************************/

package edu.niu.android.constraintlayoutexercise;

import android.os.Bundle;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity {

    /************************************************************************
     *
     * onCreate initializes and displays the application's main screen.
     *
     ************************************************************************/
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }
}