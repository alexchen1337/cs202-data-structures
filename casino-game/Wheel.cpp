/* Alex Chen & Eric Chtilianov
5/5/2024
Wheel class and methods
*/
#include "Wheel.h"
#include <cstdlib>
#include <ctime>

// Constructor initializes the wheel with zero bet amount and seeds the random number generator
Wheel::Wheel() {
    betAmount = 0;
    srand(time(nullptr)); // Seed for randomness
}

// Set up the sections of the wheel with multipliers, adjusted by the number of blank sections
void Wheel::setSections(int blankSections) {
    multipliers.clear();
    double initialMultiplier = 1.0;  // Base multiplier
    double increment = 0.5;          // Standard increment between multipliers

    // Adjust the multiplier values depending on the number of blank sections
    if (blankSections <= 1) {
        initialMultiplier = 0.5;
        increment = 0.1;
    } else if (blankSections == 5) {
        initialMultiplier = 2.0;
        increment = 0.8;
    }

    for (int i = 0; i < 10; ++i) {
        if (i < blankSections) {
            multipliers.push_back(0);  // Assign zero multiplier for blank sections
        } else {
            multipliers.push_back(initialMultiplier);
            initialMultiplier += increment;  // Increment the multiplier for subsequent sections
        }
    }

    // Assign a high multiplier to the last section if almost all are blanks
    if (blankSections == 9) {
        multipliers[9] = 10.0;  // High multiplier for the single non-blank section
    }
}


// Print the current wheel layout with multipliers
void Wheel::print() const {
    std::cout << "Wheel Layout: " << std::endl;
    for (double multiplier : multipliers) {
        std::cout << multiplier << "x  ";
    }
    std::cout << std::endl;
}

// Spin the wheel to get a random section index
int Wheel::spin() {
    return rand() % 10;  // Return a random index from 0 to 9
}

// Play the game: set the bet, print the layout, wait for spin command, and calculate profit
double Wheel::playGame(double betAmount) {
    setBetAmt(betAmount);
    print();

    std::cout << "Press 's' and enter to spin the wheel: " << std::endl;
    char input;
    std::cin >> input;  // Wait for user input to spin the wheel
    while (input != 's') {
        std::cout << "Invalid command. Press 's' and enter to spin the wheel: " << std::endl;
        std::cin >> input;
    }

    int resultIndex = spin();
    double multiplier = getMultiplier(resultIndex);
    double profit = (betAmount * multiplier) - betAmount;  // Calculate profit based on the multiplier
    std::cout << "The wheel landed on section " << resultIndex + 1 
         << " with a multiplier of " << multiplier << "x." << std::endl;
    std::cout << "Your profit/loss for this round is: $" << profit << std::endl;

    return profit; // Return the calculated profit as a double
}


// Set the bet amount if it is greater than zero
void Wheel::setBetAmt(double amount) {
    if (amount > 0) {
        betAmount = amount;
    }
}

// Return the multiplier for a given section index
double Wheel::getMultiplier(int index) const {
    if (index >= 0 && index < multipliers.size()) {
        return multipliers[index];
    }
    return 0;  // Return 0 if index is out of valid range
}

// Get the current bet amount
double Wheel::getBetAmt() const {
    return betAmount;
}

// Calculate and return the profit based on a spin
double Wheel::getProfit() {
    int index = spin();
    double profit = betAmount * multipliers[index] - betAmount;
    return profit;
}
