/* Alex Chen & Eric Chtilianov
5/5/2024
Mines class and methods
*/
#include "Mines.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

// Constructor to initialize Mines game with a given board size.
Mines::Mines(int boardSize) {
    size = boardSize; // Set the size of the board
    betAmount = 0; // Initialize betAmount to 0
    safeReveals = 0; // Initialize safeReveals to 0
    gameOverStatus = false; // Set game over status to false

    srand(time(nullptr)); // Seed random number generator

    // Initialize the board with all cells set to false (no mine)
    board.resize(size);
    for (int i = 0; i < size; i++) {
        board[i].resize(size, false);
    }

    // Initialize the revealedCells with all cells set to false (not revealed)
    revealedCells.resize(size);
    for (int i = 0; i < size; i++) {
        revealedCells[i].resize(size, false);
    }
}

// Set a given number of mines randomly on the board
void Mines::setMines(int numMines) {
    int minesPlaced = 0;
    while (minesPlaced < numMines) {
        int r = rand() % size;
        int c = rand() % size;
        if (!board[r][c]) {
            board[r][c] = true; // Place a mine at random position
            minesPlaced++;
        }
    }
}

// Print the current state of the board
void Mines::print() const {
    std::cout << "\n";
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (revealedCells[i][j]) {
                std::cout << (board[i][j] ? "X " : "O "); // Print X for mine, O for safe revealed cell
            } else {
                std::cout << "* "; // Print * for unrevealed cell
            }
        }
        std::cout << std::endl; // New line for each row
    }
}

// Uncover a cell at given coordinates
bool Mines::uncoverCell(int x, int y) {
    if (x < 0 || x >= size || y < 0 || y >= size) {
        std::cout << "Invalid cell coordinates.\n";
        return false;
    }
    if (revealedCells[x][y]) {
        std::cout << "Cell already uncovered.\n";
        return false;
    }

    revealedCells[x][y] = true; // Mark cell as revealed
    if (board[x][y]) {
        gameOverStatus = true; // Game over if mine is uncovered
        return true; // Return true if mine found
    }
    safeReveals++; // Increment safe reveal count
    return false; // Return false if no mine found
}

// Check if the game is over
bool Mines::gameOver() const {
    return gameOverStatus;
}

// Play the game until player decides to stop or hits a mine
double Mines::playGame(double betAmount, int numMines) {
    setBetAmt(betAmount);
    setMines(numMines);

    char continueGame = 'y';
    double multiplier = 1.0;
    while (!gameOverStatus && continueGame == 'y') {
        print();
        std::cout << "Enter coordinates to uncover (row, column - example 1 1): ";
        int x, y;
        // Validate input
        while (!(std::cin >> x >> y) || x < 1 || y < 1 || x > size || y > size) {
            std::cout << "Invalid coordinates. Please enter valid row and column numbers between 1 and " << size << ": ";
            std::cin.clear(); // Clear error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore bad input
        }
        if (!uncoverCell(x - 1, y - 1)) { // Adjust for zero-indexing
            if (gameOver()) {
                std::cout << "Boom! You hit a mine!" << std::endl;
                break;
            }
            // Update multiplier based on performance
            multiplier = 1.0 + 1.5 * safeReveals * numMines / (size * size);
            std::cout << "No mine hit! Current multiplier is " << multiplier << "x." << std::endl;
            print(); // Print the board again after safe reveal
            std::cout << "Continue playing? (y/n): ";
            std::cin >> continueGame;
            // Validate continue game input
            while (continueGame != 'y' && continueGame != 'n') {
                std::cout << "Invalid input. Please enter 'y' to continue or 'n' to stop: ";
                std::cin.clear(); // Clear error flag
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore bad input
                std::cin >> continueGame;
            }
        }
    }

    double totalReturn = betAmount * multiplier; // Calculate total return based on multiplier
    double profit = totalReturn - betAmount; // Calculate net profit or loss
    if (gameOverStatus) {
        profit = -betAmount; // Lose all bet if a mine is hit
    }
    std::cout << "Your profit/loss for this round is: $" << profit << std::endl;
    print(); // Show final board state

    return profit; // Return the profit or loss
}

// Set the bet amount for the game
void Mines::setBetAmt(double amount) {
    if (amount > 0) {
        betAmount = amount;
    } else {
        std::cout << "Bet amount must be positive.\n";
    }
}

// Get the current bet amount
double Mines::getBetAmt() const {
    return betAmount;
}

// Calculate profit based on current game state
double Mines::getProfit() {
    if (!gameOverStatus) {
        return betAmount * (1 + 1.5 * safeReveals); // Increment profit based on safe reveals
    }
    return -betAmount; // Lose all bet if a mine is hit
}
