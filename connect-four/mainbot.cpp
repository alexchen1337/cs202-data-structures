// Alex Chen
// main file for my connect four game, but with a super cool computer. woohoo!
// compile with "g++ mainbot.cpp C4Boardbot.cpp C4Col.cpp -o mainbot"
#include "C4Boardbot.h"   // class definition for C4Board used below

int main() {
  C4Boardbot c4;   // instantiate an instance of a C4Board object
  std::cout << "You are playing against a computer player." << std::endl;
  c4.playComputer();
}
