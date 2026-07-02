// Board.hpp
// Header file for the Board class. Handles the 3x3 grid.

#pragma once // Prevents multiple inclusions
#include <vector>

class Board {
private:
    std::vector<std::vector<char>> grid; // 2D vector to store 'X', 'O', or ' ' (space)

public:
    // Constructor: Initializes the board
    Board();

    // Displays the current board state in the console
    void display() const;

    // Resets the board to empty spaces
    void reset();

    // Checks if a specific cell is empty
    bool isCellEmpty(int row, int col) const;

    // Places a symbol ('X' or 'O') at given coordinates
    void setCell(int row, int col, char symbol);

    // Checks if the board is completely full (tie condition)
    bool isFull() const;

    // Returns the symbol at a specific cell
    char getCell(int row, int col) const;
};