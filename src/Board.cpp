// Board.cpp
// Implementation of the Board class methods.

#include "Board.hpp"
#include <iostream> // For cout and cin

// Constructor: Initializes the board with 3 rows and 3 columns
Board::Board() {
    // Resize the vector to 3x3 and fill with space ' '
    grid.resize(3, std::vector<char>(3, ' '));
}

// Display the tic-tac-toe grid
void Board::display() const {
    std::cout << "\n";
    std::cout << "  1   2   3" << std::endl; // Column headers
    for (int i = 0; i < 3; i++) {
        std::cout << i + 1 << " "; // Row header (1, 2, 3)
        for (int j = 0; j < 3; j++) {
            std::cout << grid[i][j];
            if (j < 2) std::cout << " | "; // Separator between columns
        }
        std::cout << std::endl;
        if (i < 2) std::cout << "  ---+---+---" << std::endl; // Separator between rows
    }
    std::cout << "\n";
}

// Reset all cells to empty space
void Board::reset() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grid[i][j] = ' ';
        }
    }
}

// Check if the cell at (row, col) is empty
bool Board::isCellEmpty(int row, int col) const {
    // Check bounds first (just in case)
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    return grid[row][col] == ' ';
}

// Set a cell to a specific symbol
void Board::setCell(int row, int col, char symbol) {
    if (row >= 0 && row < 3 && col >= 0 && col < 3) {
        grid[row][col] = symbol;
    }
}

// Check if the board is full (no empty spaces)
bool Board::isFull() const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] == ' ') {
                return false; // Found an empty cell
            }
        }
    }
    return true; // All cells are filled
}

// Get the symbol at a specific cell
char Board::getCell(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return '\0'; // Null character for invalid access
    }
    return grid[row][col];
}