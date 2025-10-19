// Alex Chen
// Lab 7:  N-queens using backtracking 
#include <iostream>
#include <vector>

using namespace std;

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
	// base case, checking once full
	if (pos == size){
		if (isValid(board, size)) print(board); // checks if board is valid
	}
	else{
		for (int i = 0; i < size; i++){ // place queens one by one
			board[pos] = i;
			nqueens(board, pos + 1, size); // recursive call to place queens
		}
	}
}
int main(int argc, char *argv[]) {
	int size = stoi(argv[1]);
	vector<int> board(size);
	nqueens(board, 0, size);
	return 0;
}


