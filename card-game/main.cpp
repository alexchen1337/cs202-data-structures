// Alex Chen
// main.cpp file for the simplified Blackjack game, gambling is bad for you!

#include "CardDeck.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
	char move;
	bool game = true;
	int playerWins = 0, dealerWins = 0;
	vector<int> playerCards, dealerCards;
	srand(0); // using srand to get a "random" shuffle, default seed

	CardDeck* test = new CardDeck(10); //Test deck and shuffle
	test->printDeck();
	cout << "Testing shuffle..." << endl;
	test->shuffle();
	test->printDeck();

	while (true) { // Ask user to begin playing
   			cout << "Enter 'y' to play" << endl; // Prompt the user for input
    		cin >> move; // Read the new value into 'move'

    		if (move == 'y') {
        		break; 
    		} else {
        		cerr << "Invalid input, try again." << endl; 
    		}
		}

	CardDeck* deck = new CardDeck;  // Pointer to a CardDeck object
	deck->shuffle();  // Shuffle the deck


	while(game){
		playerCards.clear(); // Clear card vectors for new game
		dealerCards.clear();
		int playerScore = 0, dealerScore = 0; // Clear scores for new game

		if (deck->getSize() < 15){ // If deck gets below 15 cards, open a new deck and shuffle
			delete deck;
			deck = new CardDeck;
			cout << endl;
			cout << "Opening a new deck." << endl;
			deck->shuffle();
			cout << "New deck is shuffled." << endl;
			cout << endl;
		}
		// Add cards to vectors, worked with Eric Chtilianov for idea to use vectors
		playerCards.push_back(deck->deal());
		playerCards.push_back(deck->deal());
		dealerCards.push_back(deck->deal());
		dealerCards.push_back(deck->deal());
		playerScore += deck->getValue(playerCards[0]) + deck->getValue(playerCards[1]);
		dealerScore += deck->getValue(dealerCards[0]) + deck->getValue(dealerCards[1]);

		cout << "Your cards: " << deck->getValue(playerCards[0]) << " & " << deck->getValue(playerCards[1])
		 << ". " << "Dealer's cards: " << deck->getValue(dealerCards[0]) << " & " << "(hidden)" << endl;
		cout << endl;

		while (true) { // Loop to ask for a hit or stand, until you either hit 21, go over 21, or stand
			if (playerScore >= 21) break; // If you hit 21, you win so break, or if you go over, you lose
			cout << "Hit or stand? (h/s)" << endl;
			cin >> move;

			if (move == 'h') {
				playerCards.push_back(deck->deal()); // Deal a new card
				playerScore += deck->getValue(playerCards[playerCards.size()-1]); // Add the value of the new card to the score
				cout << endl;
				cout << "You drew a " << deck->getValue(playerCards[playerCards.size()-1]) << ". Your score: " << playerScore << endl;
				if (playerScore >= 21) break; // If you hit 21, you win so break, or if you go over, you lose
			} else if (move == 's') {
				cout << endl;
				cout << "Your score: " << playerScore << endl;
				break;  
			} else { // Error checking for correct input
				cerr << "Invalid input, try again." << endl;
			}
		}
		
		if (playerScore > 21){ // Handling if you got over 21, so loss
			cout << "Dealer's second card is " << deck->getValue(dealerCards[1]) << ". Dealer's score: " << dealerScore << endl;
			cout << endl;
			cout << "You bust, dealer wins." << endl;
			dealerWins++;
		}
		else{
            cout << "Dealer's second card is " << deck->getValue(dealerCards[1]) << ". Dealer's score: " << dealerScore << endl; // Showing dealer's second card
            while (dealerScore < 17) { // Makes dealer draw until they have at least score of 17
                dealerCards.push_back(deck->deal());
                dealerScore += deck->getValue(dealerCards[dealerCards.size()-1]);
                cout << "Dealer draws a " << deck->getValue(dealerCards[dealerCards.size()-1]) << ". Dealer's score: " << dealerScore << endl;
            }

            // Dealer busts if he goes over 21 and you have not, so you win
            if (dealerScore > 21) { 
				cout << endl;
                cout << "Dealer bust, you win." << endl;
                playerWins++;
            } else if (dealerScore > playerScore) { // Dealer score is higher than player score when both bust
				cout << endl;
                cout << "Dealer wins." << endl;
                dealerWins++;
            } else if (playerScore > dealerScore) { // You win if your score higher when both bust
				cout << endl;
                cout << "You win." << endl;
                playerWins++;
            } else { // Tie happens if none of the past conditions are true
				cout << endl;
                cout << "Tie" << endl;  // Handle tie
            }
        }

		cout << endl;
		// Asking user if they wanna keep playing (gambling is bad for you!)
		while (true) {
   			cout << "Play again? (y/n)" << endl; // Prompt the user for input
    		cin >> move; // Read the new value into 'move'

    		if (move == 'n') {
        		game = false;
        		break; 
    		} else if (move == 'y') {
        		break; 
    		} else {
        		cerr << "Invalid input, try again." << endl; 
    		}
		}

	}
	// Printing out statistics after game is over
	cout << endl;
	cout << "Dealer wins: " << dealerWins << ". " << "Player wins: " << playerWins << "." << endl;
}
