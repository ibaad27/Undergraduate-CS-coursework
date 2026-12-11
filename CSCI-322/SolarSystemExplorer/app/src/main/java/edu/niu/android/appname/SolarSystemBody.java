/************************************************************************
 *
 * Class Name: SolarSystemBody.java
 *
 * Purpose: Stores the text information about one Solar System subject.
 *
 ************************************************************************/

package edu.niu.android.appname;

public class SolarSystemBody
{
    private String name;         // Name of the selected world.
    private String type;         // Rocky planet, gas giant, ice giant, or dwarf planet.
    private String location;     // Position in the Solar System.
    private String yearLength;   // Time required to orbit the Sun.
    private String description;  // Short factual description; images stay in resources.

    /*
     * SolarSystemBody initializes one subject using the supplied text data.
     * Each parameter supplies the matching field through its setter.
     */
    public SolarSystemBody(String newName, String newType, String newLocation,
                           String newYearLength, String newDescription)
    {
        setName(newName);
        setType(newType);
        setLocation(newLocation);
        setYearLength(newYearLength);
        setDescription(newDescription);
    }

    /*
     * getName returns this subject's name.
     */
    public String getName()
    {
        return name;
    }

    /*
     * setName stores newName as this subject's name.
     */
    public void setName(String newName)
    {
        name = newName;
    }

    /*
     * getType returns this subject's type.
     */
    public String getType()
    {
        return type;
    }

    /*
     * setType stores newType as this subject's type.
     */
    public void setType(String newType)
    {
        type = newType;
    }

    /*
     * getLocation returns this subject's location.
     */
    public String getLocation()
    {
        return location;
    }

    /*
     * setLocation stores newLocation as this subject's location.
     */
    public void setLocation(String newLocation)
    {
        location = newLocation;
    }

    /*
     * getYearLength returns this subject's orbital period.
     */
    public String getYearLength()
    {
        return yearLength;
    }

    /*
     * setYearLength stores newYearLength as this subject's orbital period.
     */
    public void setYearLength(String newYearLength)
    {
        yearLength = newYearLength;
    }

    /*
     * getDescription returns this subject's description.
     */
    public String getDescription()
    {
        return description;
    }

    /*
     * setDescription stores newDescription as this subject's description.
     */
    public void setDescription(String newDescription)
    {
        description = newDescription;
    }
}
