// Alex Chen
// Lab 1:  Tic-tac-toe solver (as requested by awesome grad TA grader Tom)
// Checks basic input to see what player won a match or whether it was a tie

#include <iostream>
#include <vector>

using namespace std;

bool isWin(vector<vector<char>> board, char player) {
  bool win;

  // Check rows
  for (int row = 0; row < board.size(); row++) {
    win = true;
    for (int col = 0; col < board[row].size(); col++) {
      // If cell contains '-' or the other player's mark, they did not win by row, so break
      if (board[row][col] != player) {
        win = false;
        break;
      }
    }
    if (win == true)
      return true;
  }

  // Check columns
  for (int col = 0; col < board[0].size(); col++) {
    win = true;
    for (int row = 0; row < board.size(); row++) {
      // If cell contains '-' or the other player's mark, they did not win by column, so break
      if (board[row][col] != player) {
        win = false;
        break;
      }
    }
    if (win == true) 
      return true;
  }

  // Check diagonals
  bool firstDiag = true, secondDiag = true;
  for (int cell = 0; cell < board.size(); cell++) {
    // If first diagnonal has '-' or other player's mark, did not win by diagonal
    if (board[cell][cell] != player) {
      firstDiag = false;
    }
    if (board[cell][board.size() - 1 - cell] != player) { // referenced for second diagonal https://stackoverflow.com/questions/12918198/how-can-i-go-through-a-2d-array-via-the-secondary-diagonal
      secondDiag = false;
    }
  }
  if (firstDiag == true || secondDiag == true)
    return true;

  return false;
}

bool isTie(vector<vector<char>> board) {
    for (int row = 0; row < board.size(); row++) {
      for (int col = 0; col < board[row].size(); col++) {
          if (board[row][col] == '-') {
              return false; // If a cell contains an empty char, then the game is not complete
          }
      }
    }
    if (!isWin(board, 'X') && !isWin(board, 'O')) // If no player has won and all cells are full, then it is a tie
        return true;
    else
        return false;
}

int main(int argc, char *argv[]) {
    int size;
    cin >> size;

    vector<vector<char>> board(size, vector<char>(size));
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            cin >> board[row][col]; // Reads input file and stores the game inside the board variable
        }
    }

    // Uses past functions to check who won or if it was a tie
    if (isWin(board, 'X')) {
        cout << "X wins" << endl;
    } else if (isWin(board, 'O')) {
        cout << "O wins" << endl;
    } else if (isTie(board)) {
        cout << "Tie" << endl;
    }
  
  return 0;
}

