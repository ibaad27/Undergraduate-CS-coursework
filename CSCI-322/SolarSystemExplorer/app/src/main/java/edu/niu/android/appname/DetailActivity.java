/************************************************************************
 *
 * Class Name: DetailActivity.java
 *
 * Purpose: Displays the selected subject's image and facts and returns to the grid.
 *
 ************************************************************************/

package edu.niu.android.appname;

import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.ImageView;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.OnApplyWindowInsetsListener;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

public class DetailActivity extends AppCompatActivity
{
    /*
     * onCreate reads the selected subject's Intent extras and displays its image
     * and facts. savedInstanceState is supplied when Android recreates this Activity.
     */
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_detail);

        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.detail_root),
                new SystemBarHandler());

        // This array matches the Model order on the main screen; images stay in resources.
        int[] subjectImageResources = {
                R.drawable.mercury, R.drawable.venus, R.drawable.earth,
                R.drawable.mars, R.drawable.jupiter, R.drawable.saturn,
                R.drawable.uranus, R.drawable.neptune, R.drawable.pluto
        };

        Intent detailIntent = getIntent();
        int subjectIndex = detailIntent.getIntExtra("subjectIndex", -1);

        // A missing or invalid selection cannot identify a subject to display.
        if (subjectIndex < 0 || subjectIndex >= subjectImageResources.length)
        {
            finish();
            return;
        }

        String subjectName = detailIntent.getStringExtra("subjectName");
        ImageView selectedSubjectImage =
                (ImageView) findViewById(R.id.selected_subject_image);
        TextView subjectNameText = (TextView) findViewById(R.id.subject_name_text);
        TextView subjectInfoText = (TextView) findViewById(R.id.subject_info_text);

        selectedSubjectImage.setImageResource(subjectImageResources[subjectIndex]);
        selectedSubjectImage.setContentDescription(subjectName);
        subjectNameText.setText(subjectName);
        subjectInfoText.setText(getString(R.string.subject_information,
                detailIntent.getStringExtra("subjectType"),
                detailIntent.getStringExtra("subjectLocation"),
                detailIntent.getStringExtra("subjectYearLength"),
                detailIntent.getStringExtra("subjectDescription")));
    }

    /*
     * goBack is the XML return Button callback. clickedView is the Button pressed.
     * finish pops this Activity from the stack and reveals the existing main screen.
     */
    public void goBack(View clickedView)
    {
        finish();
    }

    /*
     * SystemBarHandler keeps the detail screen clear of the system bars.
     */
    private class SystemBarHandler implements OnApplyWindowInsetsListener
    {
        /*
         * onApplyWindowInsets pads rootView with the supplied system bar dimensions,
         * then returns the insets so child Views can receive them normally.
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
