
/************************************************************************
Syed Mohammed Ibaad Ul Haq

Section 2

 This file contains functions for working with Sudoku grids.
*************************************************************************/
#include "settings.h"
#include "sudoku.h"
#include <vector>
#include <fstream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <set>

//function to initialize an empty Sudoku grid
void initialize_grid(SUDOKUGRID &grid) {
    grid.resize(9,9);
}

//function to set a cell in the Sudoku grid as known
void set_sudoku_cell_known(SUDOKUGRID& grid, int row, int col, int solution) {
    for (int i = 1; i <= 9; i++) {
        if (i != solution) {
            remove_sudoku_option(grid, row, col, i);
        }
    }
}

//function to set a cell in the Sudoku grid as unknown
void set_sudoku_cell_unknown(SUDOKUGRID& grid, int row, int col) {
    for (int i = 1; i <= 9; i++)
        grid.atrc(row, col).insert(i);
}

//function to remove an option from a cell in the Sudoku grid
void remove_sudoku_option(SUDOKUGRID& grid, int row, int col, int value) {
    grid.atrc(row, col).erase(value);
}

//function to handle a Sudoku cell
int handle_sudoku_cell(SUDOKUGRID &grid, int row, int col) {
    int count = 0;

    count += handle_row_for_cell(grid, row, col); 
    count += handle_col_for_cell(grid, row, col); 
    count += handle_subgrid_for_cell(grid, row, col); 

    return count;
}

//function to handle a row in the Sudoku grid
int handle_row_for_cell(SUDOKUGRID& grid, int row, int col) {
    std::set<int> unit = grid.atrc(row, col);

    if (unit.size() != 1)
        return 0;

    int result = *unit.begin();
    int removed = 0;
    for (int i = 0; i < 9; i++) {
        if (i == col) { continue; }
        if (grid.atrc(row, i).count(result) == 0) { continue; }
        if (grid.atrc(row, i).size() == 1) { continue; }
        remove_sudoku_option(grid, row, i, result);
        removed++;
    }
    return removed;
}

//function to handle a column in the Sudoku grid
int handle_col_for_cell(SUDOKUGRID& grid, int row, int col) {
    std::set<int> unit = grid.atrc(row, col);

    if (unit.size() != 1) { return 0; }

    int result = *unit.begin();
    int is_removed = 0;
    for (int i = 0; i < 9; i++) {
        if (i == row) { continue; }
        if (grid.atrc(i, col).count(result) == 0) { continue; }
        if (grid.atrc(i, col).size() == 1) { continue; }
        remove_sudoku_option(grid, i, col, result);
        is_removed++;
    }
    return is_removed;
}

//function to handle a subgrid in the Sudoku grid
int handle_subgrid_for_cell(SUDOKUGRID& grid, int row, int col) {
    std::set<int> cell = grid.atrc(row, col);

    if (cell.size() != 1)
        return 0;

    int result = *cell.begin();
    int row_beg = (row / 3) * 3;
    int col_beg = (col / 3) * 3;
    int is_removed = 0;
    for (int i = row_beg; i < row_beg + 3; i++) {
        for (int j = col_beg; j < col_beg + 3; j++) {
            if ((i == row) && (j == col)){ continue; }
            if (grid.atrc(i, j).count(result) == 0) { continue; }
            if (grid.atrc(i, j).size() == 1) { continue; }
            remove_sudoku_option(grid, i, j, result);
            is_removed++;
        }
    }
    return is_removed;
}

//function to load a Sudoku grid from a file
bool load_sudoku_grid(const std::string& filename, SUDOKUGRID& grid) {
    std::ifstream ifs(filename);
    if (!ifs) {
        std::cerr << "Failed to open file: " << filename << '\n';
        return false;
    }

    int rows, cols;
    ifs >> rows >> cols;

    if (rows != 9 || cols != 9) {
        std::cerr << "Invalid grid dimensions: " << rows << "x" << cols << '\n';
        return false;
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int value;
            ifs >> value;
            if (value == 0) {
                set_sudoku_cell_unknown(grid, r, c);
            } else {
                set_sudoku_cell_known(grid, r, c, value);
            }
        }
    }

    return true;
}

//function to print a Sudoku grid to an output stream
void print_sudoku_grid(std::ostream& ost, const SUDOKUGRID& grid, char unknown, char impossible) {
    std::set<int> unit;
    for (int row = 0; row < 9; row++) {
        if ((row == 6) || (row == 3))
            ost << "---------|---------|---------\n";
        for (int col = 0; col < 9; col++) {
            if ((col == 6) || (col == 3)) { ost << "|"; }
            unit = grid.atrc(row, col);
            if (unit.size() == 1) {
                ost << " " << *unit.begin() << " ";
            } else if (unit.size() == 0) {
                ost << " " << impossible << " ";
            } else {
                ost << " " << unknown << " ";
            }
        }
        ost << std::endl;
    }
    ost << std::endl;
}

