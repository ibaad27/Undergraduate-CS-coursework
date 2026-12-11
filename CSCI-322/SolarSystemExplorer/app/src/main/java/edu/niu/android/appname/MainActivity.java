/************************************************************************
 *
 * CSCI 322              Assignment 5              Fall 2026
 *
 * App Name: Solar System Explorer
 *
 * Class Name: MainActivity.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 10/30/2026
 *
 * Purpose: Creates nine subjects and opens the selected subject's detail screen.
 *
 ************************************************************************/

package edu.niu.android.appname;

import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.ImageButton;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.OnApplyWindowInsetsListener;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity
{
    private SolarSystemBody[] subjects;  // Nine hard-coded subject objects.

    /*
     * onCreate builds the subject array and registers the shared image click handler.
     * savedInstanceState contains any state supplied when Android recreates the Activity.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Keep the XML layout clear of system bars on the current SDK.
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main),
                new SystemBarHandler());

        createSubjects();

        int[] subjectButtonIds = {
                R.id.mercury_image_button, R.id.venus_image_button,
                R.id.earth_image_button, R.id.mars_image_button,
                R.id.jupiter_image_button, R.id.saturn_image_button,
                R.id.uranus_image_button, R.id.neptune_image_button,
                R.id.pluto_image_button
        };

        SubjectClickHandler subjectClickHandler = new SubjectClickHandler();

        // The tag connects each XML ImageButton to its subject array index.
        for (int i = 0; i < subjects.length; i++)
        {
            ImageButton subjectImageButton =
                    (ImageButton) findViewById(subjectButtonIds[i]);
            subjectImageButton.setTag(i);
            subjectImageButton.setOnClickListener(subjectClickHandler);
        }
    }

    /*
     * createSubjects instantiates all nine Models and fills them with hard-coded facts.
     * Image resources are deliberately kept outside these objects.
     */
    private void createSubjects()
    {
        subjects = new SolarSystemBody[9];

        subjects[0] = new SolarSystemBody("Mercury", "Rocky planet", "1st planet from the Sun", "88 Earth days", "The smallest planet in our solar system. Its rocky surface is covered with impact craters.");
        subjects[1] = new SolarSystemBody("Venus", "Rocky planet", "2nd planet from the Sun", "225 Earth days", "The hottest planet in our solar system. Its thick atmosphere traps heat.");
        subjects[2] = new SolarSystemBody("Earth", "Rocky planet", "3rd planet from the Sun", "365.25 Earth days", "Our home planet has liquid water on its surface and is the only world known to support life.");
        subjects[3] = new SolarSystemBody("Mars", "Rocky planet", "4th planet from the Sun", "687 Earth days", "Known as the Red Planet because of iron minerals that rust in its soil. It has two small moons.");
        subjects[4] = new SolarSystemBody("Jupiter", "Gas giant", "5th planet from the Sun", "About 12 Earth years", "The largest planet in our solar system. Its Great Red Spot is a huge, long-lasting storm.");
        subjects[5] = new SolarSystemBody("Saturn", "Gas giant", "6th planet from the Sun", "About 29.4 Earth years", "The second-largest planet. Its bright ring system contains countless pieces of ice and rock.");
        subjects[6] = new SolarSystemBody("Uranus", "Ice giant", "7th planet from the Sun", "About 84 Earth years", "This cold world rotates almost on its side. William Herschel discovered it in 1781.");
        subjects[7] = new SolarSystemBody("Neptune", "Ice giant", "8th planet from the Sun", "About 165 Earth years", "The most distant planet from the Sun. It was discovered in 1846 with help from mathematical predictions.");
        subjects[8] = new SolarSystemBody("Pluto", "Dwarf planet", "In the Kuiper Belt", "About 248 Earth years", "An icy dwarf planet beyond Neptune. NASA's New Horizons spacecraft flew past it in 2015.");
    }

    /*
     * SubjectClickHandler handles selections from all nine ImageButtons.
     */
    private class SubjectClickHandler implements View.OnClickListener
    {
        /*
         * onClick uses the clicked View's tag to select a Model, then passes its
         * text and array index to DetailActivity using the Intent extras discussed
         * in Chapter 4. No image data is stored in or passed through a Model.
         */
        @Override
        public void onClick(View selectedView)
        {
            int subjectIndex = (Integer) selectedView.getTag();
            SolarSystemBody selectedSubject = subjects[subjectIndex];

            Intent detailIntent = new Intent(MainActivity.this, DetailActivity.class);
            detailIntent.putExtra("subjectIndex", subjectIndex);
            detailIntent.putExtra("subjectName", selectedSubject.getName());
            detailIntent.putExtra("subjectType", selectedSubject.getType());
            detailIntent.putExtra("subjectLocation", selectedSubject.getLocation());
            detailIntent.putExtra("subjectYearLength", selectedSubject.getYearLength());
            detailIntent.putExtra("subjectDescription", selectedSubject.getDescription());
            startActivity(detailIntent);
        }
    }

    /*
     * SystemBarHandler keeps the main screen below the status bar and above navigation.
     */
    private class SystemBarHandler implements OnApplyWindowInsetsListener
    {
        /*
         * onApplyWindowInsets applies the supplied system bar dimensions as padding
         * on rootView and returns the insets for normal child View dispatch.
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
