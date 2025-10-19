// Alex Chen
// Lab 0: Finding gold!!
// Finding the amount of gold in a given a .txt gold map file
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {

	int gold_amt = 0;
	char currentChar;

	// Read all characters individually
	while (cin.get(currentChar)) {
		// If char has gold, add to the gold amount accordingly
		if (currentChar >= 'A' && currentChar <= 'Z') {
			gold_amt += currentChar - 'A' + 1;
		}
	}

	cout << gold_amt << endl;

	// test
	return 0;

}

