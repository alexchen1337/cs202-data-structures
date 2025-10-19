// Alex Chen
// C4Board class with methods to use for the game
#include "C4Board.h"

C4Board::C4Board(){
    numCols = 7;
}

void C4Board::display(){
    for (int num = 0; num < numCols; num++){ // Display all column numbers above said column
        std::cout << num << "   "; // Added 3 spaces in between each num for better formatting
    }
    std::cout << std::endl;
    for (int i = board[0].getMaxDiscs() - 1; i >= 0; i--){
        for (int j = 0; j < numCols; j++){
            std::cout << board[j].getDisc(i) << " | "; // Adding a '|' to discern the columns
        }
        std::cout << std::endl;
    }
}

void C4Board::play(){
    char player1 = 'X', player2 = 'O';
    int turnCounter = 0, totalDiscs = 0, move; // Keeping track of whose turn and total discs for full game
    char currentTurn;

    while(true){
        if (turnCounter % 2 == 0){ // Using modular divison and turnCounter to determine whose turn it is
            currentTurn = player1;
        }
        else{
            currentTurn = player2;
        }

        display();
        std::cout << currentTurn << "'s turn, enter the column  to put your disc in [range 0-6], or enter -1 to end the game." << std::endl;
        std::cin >> move;

        if (move == -1){ // If user enters -1, end the game
            break;
        }
        // Error checking
        if (move < 0 || move > numCols - 1 || board[move].isFull()){ //If move is out of bounds or col is full, output error message
            std::cerr << "Invalid attempt, try again." << std::endl;
            continue; // referenced https://www.w3schools.com/cpp/cpp_break.asp
        }
        else{
            char currentDisc = currentTurn;
            board[move].addDisc(currentDisc); // Add the current turn then increment the turn counter
            turnCounter++;
            totalDiscs++;
        }

        // Checking for a win
        if (check_winner(currentTurn)){
            display();
            std::cout << currentTurn << " has won." << std::endl;
            break;
        }
        // Check for a tie
        if (totalDiscs == numCols*board[0].getMaxDiscs()){
            display();
            std::cout << "Tie" << std::endl;
            break;
        }
    }
}

bool C4Board::check_winner(char player){ // Asked TA for help on brute-force method for check_winner
    bool win = false;
    for (int i = 0; i < numCols; i++){
        for (int j = 0; j < board[0].getMaxDiscs(); j++){
            // Checking horizontal, making sure there are enough discs to check (i.e. 4 col to check)
            if (j + 3 < board[0].getMaxDiscs() && (board[i].getDisc(j) == player && 
                 board[i].getDisc(j + 1) == player &&
                 board[i].getDisc(j + 2) == player &&
                 board[i].getDisc(j + 3) == player)) {
                win = true;
                break;
            }

            // Check vertical, same logic, but making sure there are enough rows to check
            if (i + 3 < numCols && (board[i].getDisc(j) == player &&
                 board[i + 1].getDisc(j) == player &&
                 board[i + 2].getDisc(j) == player &&
                 board[i + 3].getDisc(j) == player)) {
                win = true;
                break;
            }

            // Check first diagonal
            if (i + 3 < numCols && j + 3 < board[0].getMaxDiscs() && // Same logic applies, has to check for both rows and cols now
                (board[i].getDisc(j) == player &&
                 board[i + 1].getDisc(j + 1) == player &&
                 board[i + 2].getDisc(j + 2) == player &&
                 board[i + 3].getDisc(j + 3) == player)) {
                win = true;
                break;
            }

            // Check second diagonal
            if (i - 3 >= 0 && j + 3 < board[0].getMaxDiscs() &&
                (board[i].getDisc(j) == player &&
                 board[i - 1].getDisc(j + 1) == player &&
                 board[i - 2].getDisc(j + 2) == player &&
                 board[i - 3].getDisc(j + 3) == player)) {
                win = true;
                break;
            }
        }
    }
    return win; // If every if-statement has not set game to true, then win is false
}
/*void C4Board::playComputer(){
    std::cout << "You are 'X', the computer player is 'O'." << std::endl;
    char player1 = 'X', computer = 'O';
    int turnCounter = 0, totalDiscs = 0, flag = 0, move; // Keeping track of whose turn and total discs for full game
    char currentTurn;

    while(true){
        if (turnCounter % 2 == 0){ // Using modular divison and turnCounter to determine whose turn it is
            currentTurn = player1;
        }
        else{
            currentTurn = computer;
        }

        display();
        std::cout << currentTurn << "'s turn, enter the column  to put your disc in [range 0-6], or enter -1 to end the game." << std::endl;
        if (currentTurn == player1){
            std::cin >> move;
            if (move == -1){
                break;
            }
            // Error checking
            if (move < 0 || move > numCols - 1 || board[move].isFull()){ //If move is out of bounds or col is full, output error message
                std::cerr << "Invalid attempt, try again." << std::endl;
                continue; // referenced https://www.w3schools.com/cpp/cpp_break.asp
            }
            else{
                char currentDisc = currentTurn;
                board[move].addDisc(currentDisc); // Add the current turn then increment the turn counter
                turnCounter++;
                totalDiscs++;
            }
        }
        else{ // Computer player just puts disc on far left column, if full, moves over one
            while(board[flag].isFull()){ // Incrementing flag so computer will move over if column is full
                flag++;
            }
            board[flag].addDisc(computer); // Add the computer player's move then increment the turn counter
            turnCounter++;
            totalDiscs++;
        }

        // Checking for a win
        if (check_winner(currentTurn)){
            display();
            std::cout << currentTurn << " has won." << std::endl;
            break;
        }
        // Check for a tie
        if (totalDiscs == numCols*board[0].getMaxDiscs()){ // Checking for a tie
            display();
            std::cout << "Tie." << std::endl;
            break;
        }
    }
}*/
