// Alex Chen
// Header file for C4Boardbot.cpp
#include "C4Col.h"

class C4Boardbot {
  private:
    int numCols; // max_cols = 7
    C4Col board[7]; // make the board with the col class to create a 7x6 board

  public:
    C4Boardbot(); // default constructor
    void display(); // displays the current board
    void play(); // function to start and run through the game
    bool check_winner(char); // helper function to check if there is a winner after every turn
    void playComputer(); // play with computer player
};
