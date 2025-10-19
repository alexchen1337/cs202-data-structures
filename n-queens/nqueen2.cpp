// Alex Chen
// Lab 7:  N-queens using "constrained" backtracking 

#include <iostream>
#include <vector>

using namespace std;

int BOARDS = 0; // count total number of boards

bool isValid(const vector<int> &board, int size){
    for (int i = 0; i < size; ++i){ // iterate through queens
        for (int j = i + 1; j < size; ++j){
            // Check if two queens are in same row or same diagonal
            if (board[i] == board[j] || abs(i - j) == abs(board[i] - board[j])) return false;
        }
    }
    return true;
}

//helper function to print board
void print(vector<int> &board){
	cout << board[0];
    for (size_t i = 1; i < board.size(); i++){
        cout << ", " << board[i];
    }
    cout << endl;
}
void nqueens(vector<int> &board, int pos, int size){
	BOARDS++;
	if (pos == size){ // if queens are placed, print board
		print(board);
	}
	else{
		for (int i = 0; i < size; i++){
			board[pos] = i;
			if (isValid(board, pos + 1)){  // Check if the position is valid right after each queen is placed
				nqueens (board, pos + 1, size); // if valid, move to next row
			}
		}
	}
}
int main(int argc, char *argv[]) {
	int size = stoi(argv[1]);
	vector<int> board(size);
	nqueens(board, 0, size);
	cerr << "total boards:" << BOARDS << endl;
	return 0;
}


