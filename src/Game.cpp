// Game.cpp
// Implementation of the Game logic, including Win/Draw, AI, Scores, Replay, and File Handling.

#include "Game.hpp"
#include <iostream>
#include <cstdlib>  // For rand() and srand()
#include <ctime>    // For time() to seed random

// Constructor
Game::Game() {
    // Seed the random number generator for AI
    srand(static_cast<unsigned int>(time(nullptr)));
    
    board.reset();
    currentPlayer = 'X'; // X always starts
    isGameOver = false;
    gameMode = 1; // Default mode
}

// Display welcome menu and get mode
void Game::displayWelcome() {
    std::cout << "=========================\n";
    std::cout << "   WELCOME TO TIC TAC TOE \n";
    std::cout << "=========================\n";
    std::cout << "Select Game Mode:\n";
    std::cout << "1. Player vs Player (2 Players)\n";
    std::cout << "2. Player vs Computer (AI)\n";
    std::cout << "Enter choice (1 or 2): ";
    std::cin >> gameMode;

    // Input validation
    while (gameMode != 1 && gameMode != 2) {
        std::cout << "Invalid choice! Please enter 1 or 2: ";
        std::cin >> gameMode;
    }
    std::cout << "\nGame Started! Player X goes first.\n";
}

// Check if the current symbol has won
bool Game::checkWin(char symbol) const {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board.getCell(i, 0) == symbol && board.getCell(i, 1) == symbol && board.getCell(i, 2) == symbol)
            return true;
    }
    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board.getCell(0, j) == symbol && board.getCell(1, j) == symbol && board.getCell(2, j) == symbol)
            return true;
    }
    // Check diagonals
    if (board.getCell(0, 0) == symbol && board.getCell(1, 1) == symbol && board.getCell(2, 2) == symbol)
        return true;
    if (board.getCell(0, 2) == symbol && board.getCell(1, 1) == symbol && board.getCell(2, 0) == symbol)
        return true;

    return false;
}

// Check if the game is a draw
bool Game::checkDraw() const {
    return board.isFull();
}

// Switch the current player
void Game::switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

// Get move from a human player
void Game::getPlayerMove() {
    int row, col;
    bool valid = false;
    do {
        std::cout << "Player " << currentPlayer << ", enter your move (row and column, e.g., 1 2): ";
        std::cin >> row >> col;
        // Convert to 0-based index
        row--;
        col--;

        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board.isCellEmpty(row, col)) {
            board.setCell(row, col, currentPlayer);
            valid = true;
        } else {
            std::cout << "Invalid move! Cell is occupied or out of bounds. Try again.\n";
        }
    } while (!valid);
}

// Get move from AI (Random moves - Easy AI)
void Game::getAIMove() {
    std::cout << "Computer (AI) is thinking...\n";
    int row, col;
    do {
        // Generate random numbers between 0 and 2
        row = rand() % 3;
        col = rand() % 3;
    } while (!board.isCellEmpty(row, col)); // Keep searching until an empty cell is found

    board.setCell(row, col, currentPlayer);
    std::cout << "AI placed " << currentPlayer << " at position (" << row + 1 << ", " << col + 1 << ")\n";
}

// Ask the player if they want to replay
bool Game::askForReplay() {
    char choice;
    std::cout << "\nDo you want to play again? (y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        return true;
    }
    return false;
}

// Main game loop
void Game::run() {
    displayWelcome();

    bool playing = true; // Controls the whole session

    while (playing) {
        // Reset board and flags for a new match
        board.reset();
        currentPlayer = 'X';
        isGameOver = false;

        // Inner game loop (one match)
        while (!isGameOver) {
            // Display the board
            board.display();

            // Get the move based on game mode and current player
            if (gameMode == 1) {
                // Player vs Player
                getPlayerMove();
            } else { // gameMode == 2
                // Player vs AI
                if (currentPlayer == 'X') {
                    // Human is X
                    getPlayerMove();
                } else {
                    // AI is O
                    getAIMove();
                }
            }

            // Check for win
            if (checkWin(currentPlayer)) {
                board.display();
                std::cout << "*************************\n";
                std::cout << "   PLAYER " << currentPlayer << " WINS! CONGRATULATIONS!   \n";
                std::cout << "*************************\n";
                
                // ---------- NEW SCORE UPDATE ----------
                scoreManager.updateScore(currentPlayer); // Update score for winner
                // --------------------------------------
                isGameOver = true;
                break;
            }

            // Check for draw
            if (checkDraw()) {
                board.display();
                std::cout << "*************************\n";
                std::cout << "        IT'S A DRAW!            \n";
                std::cout << "*************************\n";
                
                // ---------- NEW SCORE UPDATE ----------
                scoreManager.updateScore('D'); // 'D' for Draw
                // --------------------------------------
                isGameOver = true;
                break;
            }

            // Switch to the other player for the next turn
            switchPlayer();
        }

        // ---------- NEW FEATURES: Display Score, Save to File, Replay ----------
        // 1. Show the updated scoreboard
        scoreManager.displayScore();

        // 2. Save the history to the file (match_history.txt)
        scoreManager.saveToFile();

        // 3. Ask if user wants to play again
        if (!askForReplay()) {
            playing = false; // Exit the outer loop, end the program
            std::cout << "\nThanks for playing! Goodbye.\n";
        } else {
            std::cout << "\nStarting a new match...\n";
            // Outer loop continues, which resets the board and starts a new match
        }
        // ------------------------------------------------------------------------
    }
}