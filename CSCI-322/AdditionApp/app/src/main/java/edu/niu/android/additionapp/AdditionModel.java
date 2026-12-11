/************************************************************************
 *
 * Class Name: AdditionModel.java
 *
 * Purpose: Stores two integer values and calculates their sum.
 *
 ************************************************************************/

package edu.niu.android.additionapp;

public class AdditionModel
{
    private int firstNumber;
    private int secondNumber;

    /*
     * AdditionModel initializes the two integer values.
     */
    public AdditionModel(int firstNumber, int secondNumber)
    {
        setFirstNumber(firstNumber);
        setSecondNumber(secondNumber);
    }

    /*
     * getFirstNumber returns the first integer value.
     */
    public int getFirstNumber()
    {
        return firstNumber;
    }

    /*
     * getSecondNumber returns the second integer value.
     */
    public int getSecondNumber()
    {
        return secondNumber;
    }

    /*
     * setFirstNumber validates and stores the first integer value.
     */
    public void setFirstNumber(int firstNumber)
    {
        if (firstNumber >= 0)
            this.firstNumber = firstNumber;
    }

    /*
     * setSecondNumber validates and stores the second integer value.
     */
    public void setSecondNumber(int secondNumber)
    {
        if (secondNumber >= 0)
            this.secondNumber = secondNumber;
    }

    /*
     * getSum returns the sum of the two integer values.
     */
    public int getSum()
    {
        return firstNumber + secondNumber;
    }
}