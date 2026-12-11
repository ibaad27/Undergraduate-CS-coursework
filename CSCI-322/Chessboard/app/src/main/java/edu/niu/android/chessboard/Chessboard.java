/************************************************************************
 *
 * CSCI 322              Assignment 7              Fall 2026
 *
 * App Name: Chessboard
 *
 * Class Name: Chessboard.java
 *
 * Developer(s): SYED MOHAMMED IBAAD UL HAQ
 *
 * Due Date: 12/4/2026
 *
 * Purpose: Stores the starting pieces and acts as the Controller for the View.
 *
 ************************************************************************/

package edu.niu.android.chessboard;

public class Chessboard
{
    public static final int BOARD_SIZE = 8;

    private final String[][] pieces;

    /*
     * Chessboard creates the eight-by-eight starting position. Both back ranks
     * contain R, N, B, Q, K, B, N, R from left to right, with a pawn rank beside
     * each. Empty squares use an empty String. Black starts at the top.
     */
    public Chessboard()
    {
        pieces = new String[BOARD_SIZE][BOARD_SIZE];
        String[] backRank = {"R", "N", "B", "Q", "K", "B", "N", "R"};

        for (int row = 0; row < BOARD_SIZE; row++)
        {
            for (int column = 0; column < BOARD_SIZE; column++)
            {
                if (row == 0 || row == BOARD_SIZE - 1)
                {
                    pieces[row][column] = backRank[column];
                }
                else if (row == 1 || row == BOARD_SIZE - 2)
                {
                    pieces[row][column] = "P";
                }
                else
                {
                    pieces[row][column] = "";
                }
            }
        }
    }

    /*
     * displayBoard acts as the Controller by sending each stored piece to
     * chessboardView at its corresponding zero-based row and column.
     */
    public void displayBoard(ChessboardView chessboardView)
    {
        for (int row = 0; row < BOARD_SIZE; row++)
        {
            for (int column = 0; column < BOARD_SIZE; column++)
            {
                chessboardView.setPiece(row, column, pieces[row][column]);
            }
        }
    }
}
