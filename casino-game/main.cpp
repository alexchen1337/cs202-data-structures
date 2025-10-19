/* Alex Chen & Eric Chtilianov
   5/5/2024
   Gambling game that allows user to bet a certain amount of money on two different games, a spinning wheel and a mines game.
   */
#include <iostream>
#include <limits>
#include <iomanip>
#include "User.h"
#include "Wheel.h"
#include "Mines.h"

using namespace std;

int main() {
	string userName;
	double initialMoney;

	// Greet the user and prompt for their name
	cout << "Welcome to your gambling addiction, what is your name?" << endl;
	getline(cin, userName);  // Read the user's name

	// Ask the user how much money they want to start with
	cout << "How much money do you want to put in " << userName << "? (Decimal allowed)" << endl;
	while (!(cin >> initialMoney) || initialMoney < 1) {
		cout << "Invalid input. Please enter a positive number greater than 0." << endl;
		cin.clear();  // Clear the error state of cin
		cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard the incorrect input
	}

	User user(userName, initialMoney); // Create a User object with the name and initial money
	char continueGame = 'y'; // Variable to control the game loop
	char gameChoice; // Variable to store the user's choice of game

	// Main game loop; continue while user chooses to continue and has money
	while (continueGame == 'y' && user.getMoney() > 0) {
		cout << userName << ", choose your game: Wheel (w) or Mines (m): ";
		cin >> gameChoice;
		cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore leftover newline

		// Validate game choice
		while (gameChoice != 'w' && gameChoice != 'W' && gameChoice != 'm' && gameChoice != 'M') {
			cout << "Invalid input. Please enter 'w' for Wheel or 'm' for Mines: ";
			cin >> gameChoice;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}

		double betAmount; // Variable to store the bet amount
		cout << "Enter your bet amount: ";
		// Validate bet amount
		while (!(cin >> betAmount) || betAmount <= 0 || betAmount > user.getMoney()) {
			cout << "Invalid input. Please enter a positive number up to your total money ($";
			cout << fixed << setprecision(2) << user.getMoney() << "): ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}

		double profit = 0; // Initialize profit or loss to 0
		// Execute game logic based on the choice
		if (gameChoice == 'w' || gameChoice == 'W') {
			Wheel wheel;  // Create a new Wheel object
			int blankSections;
			cout << "Enter the number of blank sections on the wheel (1-9): ";
			while (!(cin >> blankSections) || blankSections < 1 || blankSections > 9) {
				cout << "Invalid input. Please enter a number between 1 and 9: ";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			wheel.setSections(blankSections); // Set the sections on the wheel
			profit = wheel.playGame(betAmount); // Play the game
		}
		else if (gameChoice == 'm' || gameChoice == 'M') {
			Mines mines(6); // Create a Mines game with 6x6 grid
			int numMines;
			cout << "Enter the number of mines (1-35): ";
			while (!(cin >> numMines) || numMines < 1 || numMines > 35) {
				cout << "Invalid input. Please enter a number between 1 and 35: ";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			profit = mines.playGame(betAmount, numMines);
		}

		user.updateMoney(profit); // Update the user's money based on game results
		cout << "Your current balance is $";
		cout << fixed << setprecision(2) << user.getMoney() << endl;

		// Check if the user can continue playing
		if (user.getMoney() > 0) {
			cout << "Do you want to continue playing " << userName << "? (y/n): ";
			cin >> continueGame;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			while (continueGame != 'y' && continueGame != 'n') {
				cout << "Invalid input. Please enter 'y' to continue or 'n' to stop: ";
				cin >> continueGame;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
		} else {
			cout << "You're out of money! Game over, " << userName << "." << endl;
			continueGame = 'n'; // End the game if user is out of money
		}
	}

	// Farewell message and display stats
	cout << "Thank you for playing, " << userName << "! Hope to see you again." << endl;
	cout << endl;
	cout << "Stats:" << endl;
	cout << endl;
	user.print(); // Print the user's final stats
	return 0; // Exit the program
}
