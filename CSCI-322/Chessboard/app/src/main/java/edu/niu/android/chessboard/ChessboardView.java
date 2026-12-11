/************************************************************************
 *
 * CSCI 322              Assignment 7              Fall 2026
 *
 * App Name: Chessboard
 *
 * Class Name: ChessboardView.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 12/4/2026
 *
 * Purpose: Builds and sizes a square board with bold, contrasting piece labels.
 *
 ************************************************************************/

package edu.niu.android.chessboard;

import android.content.Context;
import android.graphics.Typeface;
import android.util.AttributeSet;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.TextView;

import androidx.core.content.ContextCompat;

public class ChessboardView extends ViewGroup
{
    private final TextView[][] squares;

    /*
     * ChessboardView creates the board's TextViews when inflated from XML.
     * context supplies the orientation-specific colors and attributes contains
     * the XML layout attributes.
     */
    public ChessboardView(Context context, AttributeSet attributes)
    {
        super(context, attributes);
        squares = new TextView[Chessboard.BOARD_SIZE][Chessboard.BOARD_SIZE];
        buildBoard(context);
    }

    /*
     * buildBoard creates 64 centered, bold TextViews using context. Alternating
     * squares use black in portrait and teal in landscape. Their text uses
     * white on dark squares and black on white squares for clear contrast.
     */
    private void buildBoard(Context context)
    {
        int darkColor = ContextCompat.getColor(context, R.color.dark_square);
        int lightColor = ContextCompat.getColor(context, R.color.white);

        for (int row = 0; row < Chessboard.BOARD_SIZE; row++)
        {
            for (int column = 0; column < Chessboard.BOARD_SIZE; column++)
            {
                boolean lightSquare = (row + column) % 2 == 0;
                TextView square = new TextView(context);
                square.setGravity(Gravity.CENTER);
                square.setTypeface(Typeface.DEFAULT, Typeface.BOLD);
                square.setIncludeFontPadding(false);
                square.setSingleLine(true);
                square.setBackgroundColor(lightSquare ? lightColor : darkColor);
                square.setTextColor(ContextCompat.getColor(context,
                        lightSquare ? R.color.black : R.color.white));
                squares[row][column] = square;
                addView(square, new LayoutParams(
                        LayoutParams.WRAP_CONTENT, LayoutParams.WRAP_CONTENT));
            }
        }
    }

    /*
     * setPiece displays piece in the square at the supplied zero-based row and
     * column. The Model calls this method to populate the starting position.
     */
    public void setPiece(int row, int column, String piece)
    {
        squares[row][column].setText(piece);
    }

    /*
     * onMeasure chooses a square side from the available width and height
     * specifications, then measures each child to occupy one eighth of it.
     * The bold letter size is 60 percent of a cell's shorter dimension.
     */
    @Override
    protected void onMeasure(int widthMeasureSpec, int heightMeasureSpec)
    {
        int side = Math.min(MeasureSpec.getSize(widthMeasureSpec),
                MeasureSpec.getSize(heightMeasureSpec));
        setMeasuredDimension(side, side);

        for (int row = 0; row < Chessboard.BOARD_SIZE; row++)
        {
            for (int column = 0; column < Chessboard.BOARD_SIZE; column++)
            {
                int cellWidth = (column + 1) * side / Chessboard.BOARD_SIZE
                        - column * side / Chessboard.BOARD_SIZE;
                int cellHeight = (row + 1) * side / Chessboard.BOARD_SIZE
                        - row * side / Chessboard.BOARD_SIZE;
                TextView square = squares[row][column];
                square.setTextSize(TypedValue.COMPLEX_UNIT_PX,
                        Math.min(cellWidth, cellHeight) * 0.60f);
                square.measure(MeasureSpec.makeMeasureSpec(cellWidth, MeasureSpec.EXACTLY),
                        MeasureSpec.makeMeasureSpec(cellHeight, MeasureSpec.EXACTLY));
            }
        }
    }

    /*
     * onLayout places every square within the View's supplied bounds. changed
     * indicates whether those bounds changed. Integer boundaries share all
     * available pixels between the eight rows and columns without leaving gaps.
     */
    @Override
    protected void onLayout(boolean changed, int left, int top, int right, int bottom)
    {
        int side = right - left;

        for (int row = 0; row < Chessboard.BOARD_SIZE; row++)
        {
            for (int column = 0; column < Chessboard.BOARD_SIZE; column++)
            {
                squares[row][column].layout(
                        column * side / Chessboard.BOARD_SIZE,
                        row * side / Chessboard.BOARD_SIZE,
                        (column + 1) * side / Chessboard.BOARD_SIZE,
                        (row + 1) * side / Chessboard.BOARD_SIZE);
            }
        }
    }
}
