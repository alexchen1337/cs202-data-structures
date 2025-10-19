// Alex Chen
// Lab 1:  Tic-tac-toe
// This program allows for two players to choose the size of a board, then play the tic-tac-toe game

#include <iostream>
#include <vector>

using namespace std;

// Function prints the current tic-tac-toe board
void showBoard(vector<vector<char>> board) {
  for(int i = 0; i < board.size(); i++) {
    for(int j = 0; j < board[i].size(); j++) {
      if (j > 0) cout << ' ';
      cout << board[i][j];
    }
    cout << endl; // Goes to new line after row is complete
  }
}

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
  char currentTurn, playerX = 'X', playerO = 'O';
  int counter = 1; // Initializing a counter to determine whose turn it is

  cout << "Enter the board size for Tic-Tac-Toe" << endl;
  cin >> size;

  // Initializes 2D vector of size inputted by user, then filling each element with '-'
  vector<vector<char>> board(size, vector<char>(size, '-')); // referenced for initializing with certain char https://www.dcs.bbk.ac.uk/~roger/cpp/week13.htm#:~:text=To%20initialize%20a%20two%2Ddimensional,vector(5))%3B

  while (true) {
    int row, col;

    // Uses counter and modular division to determine who's turn it is, if even, O's turn, if odd, X's turn
    if (counter % 2 == 1) {
      currentTurn = playerX;
    }
    else {
      currentTurn = playerO;
    }
    cout << "Current Turn: " << currentTurn << ", enter move in two inputs (row then column) in range [0, board size -1]. Make sure to press enter after each input." << endl;
    cin >> row >> col;
    // Error handling for if it is in bounds and if the cell is empty
    if (row >= 0 && row < size && col >= 0 && col < size && board[row][col] == '-') {
      board[row][col] = currentTurn;
      counter++; // Adding to counter to make it the other player's turn
    }
    else {
      cout << "Invalid input, try again" << endl;
    }

    // Checking for a win or tie after every turn
    if (isWin(board, currentTurn)) {
      cout << currentTurn << " wins" << endl;
      break;
    }
    else if (isTie(board)) {
      cout << "Tie" << endl;
      break;
    }

    showBoard(board);
  }

  return 0;

}

