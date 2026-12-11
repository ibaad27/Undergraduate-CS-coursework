/************************************************************************
 *
 * Class Name: ColorModel.java
 *
 * Purpose: Stores and validates the red, green, and blue values
 * used to create the selected color.
 *
 ************************************************************************/

package edu.niu.android.colorapp;

public class ColorModel
{
    private int red;
    private int green;
    private int blue;

    /*
     * ColorModel initializes the red, green, and blue values.
     */
    public ColorModel(int red, int green, int blue)
    {
        setRed(red);
        setGreen(green);
        setBlue(blue);
    }

    /*
     * getRed returns the red value.
     */
    public int getRed()
    {
        return red;
    }

    /*
     * getGreen returns the green value.
     */
    public int getGreen()
    {
        return green;
    }

    /*
     * getBlue returns the blue value.
     */
    public int getBlue()
    {
        return blue;
    }

    /*
     * setRed validates and stores the red value from 0 through 255.
     */
    public void setRed(int red)
    {
        if (red < 0)
            this.red = 0;
        else if (red > 255)
            this.red = 255;
        else
            this.red = red;
    }

    /*
     * setGreen validates and stores the green value from 0 through 255.
     */
    public void setGreen(int green)
    {
        if (green < 0)
            this.green = 0;
        else if (green > 255)
            this.green = 255;
        else
            this.green = green;
    }

    /*
     * setBlue validates and stores the blue value from 0 through 255.
     */
    public void setBlue(int blue)
    {
        if (blue < 0)
            this.blue = 0;
        else if (blue > 255)
            this.blue = 255;
        else
            this.blue = blue;
    }
}