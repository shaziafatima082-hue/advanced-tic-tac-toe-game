// ScoreManager.cpp
// Implementation of score and file handling.

#include "ScoreManager.hpp"
#include <iostream>
#include <fstream>  // For file operations (ifstream, ofstream)
#include <string>

// Constructor
ScoreManager::ScoreManager() : xWins(0), oWins(0), draws(0), totalGames(0) {
    // Try to load existing history when the game starts
    loadFromFile();
}

// Update scores based on winner
void ScoreManager::updateScore(char winner) {
    totalGames++;
    if (winner == 'X') {
        xWins++;
    } else if (winner == 'O') {
        oWins++;
    } else if (winner == 'D') {
        draws++;
    }
}

// Display the scoreboard
void ScoreManager::displayScore() const {
    std::cout << "\n========= SCOREBOARD =========\n";
    std::cout << "  Player X Wins : " << xWins << "\n";
    std::cout << "  Player O Wins : " << oWins << "\n";
    std::cout << "  Draws (Ties)  : " << draws << "\n";
    std::cout << "  Total Games   : " << totalGames << "\n";
    std::cout << "===============================\n\n";
}

// Save scores to a text file
void ScoreManager::saveToFile() const {
    std::ofstream outFile(fileName); // Open file (overwrites old one)
    if (outFile.is_open()) {
        outFile << "X_Wins: " << xWins << "\n";
        outFile << "O_Wins: " << oWins << "\n";
        outFile << "Draws: " << draws << "\n";
        outFile << "Total_Games: " << totalGames << "\n";
        outFile.close();
        // std::cout << "History saved to " << fileName << std::endl; // Optional
    } else {
        std::cerr << "Error: Could not save history to file!\n";
    }
}

// Load scores from a text file
void ScoreManager::loadFromFile() {
    std::ifstream inFile(fileName);
    std::string label;
    int value;

    if (inFile.is_open()) {
        // Read line by line: format "X_Wins: 5"
        if (inFile >> label >> value) xWins = value;
        if (inFile >> label >> value) oWins = value;
        if (inFile >> label >> value) draws = value;
        if (inFile >> label >> value) totalGames = value;
        inFile.close();
        // std::cout << "History loaded from " << fileName << std::endl;
    }
    // If file doesn't exist, keep default 0 values.
}

// Reset all history
void ScoreManager::resetHistory() {
    xWins = 0;
    oWins = 0;
    draws = 0;
    totalGames = 0;
    saveToFile(); // Save empty history to file
    std::cout << "History has been reset!\n";
}