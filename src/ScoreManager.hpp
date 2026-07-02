// ScoreManager.hpp
// Manages scores, match history, and file I/O.

#pragma once
#include <string>

class ScoreManager {
private:
    int xWins;      // Total wins for Player X
    int oWins;      // Total wins for Player O
    int draws;      // Total draws
    int totalGames; // Total games played

    // File name to store history
    const std::string fileName = "match_history.txt";

public:
    // Constructor: Initializes scores to 0 and tries to load existing history
    ScoreManager();

    // Updates the score based on winner ('X', 'O', or 'D' for Draw)
    void updateScore(char winner);

    // Displays the current scoreboard in the console
    void displayScore() const;

    // Saves the current statistics to a file (match_history.txt)
    void saveToFile() const;

    // Loads statistics from the file (if it exists)
    void loadFromFile();

    // Resets all statistics to 0
    void resetHistory();
};