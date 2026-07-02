// Game.hpp
// Header file for the Game class. Manages the game loop, players, and AI.

#pragma once
#include "Board.hpp"
#include "ScoreManager.hpp" // Include the new ScoreManager

class Game {
private:
    Board board;                // Instance of the Board
    ScoreManager scoreManager;  // Instance of ScoreManager to handle scores and history
    char currentPlayer;         // 'X' or 'O'
    int gameMode;               // 1 = Player vs Player, 2 = Player vs AI
    bool isGameOver;            // Flag to stop the loop

    // Private helper methods
    bool checkWin(char symbol) const;
    bool checkDraw() const;
    void switchPlayer();
    void getPlayerMove();
    void getAIMove();
    void displayWelcome();
    bool askForReplay();        // New method for replay option

public:
    // Constructor: Initializes the game
    Game();

    // Main game loop
    void run();
};