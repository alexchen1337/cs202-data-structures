/* Alex Chen & Eric Chtilianov
5/5/2024
Mines header
*/
#ifndef MINES_H
#define MINES_H

#include <vector>

class Mines {
private:
    int size;
    std::vector<std::vector<bool>> board;  // True if mine is present
    std::vector<std::vector<bool>> revealedCells;  // True if the cell is revealed
    double betAmount;
    int safeReveals;
    bool gameOverStatus;

public:
    Mines(int boardSize = 6);
    void setMines(int numMines);
    void print() const;
    bool uncoverCell(int x, int y);
    bool gameOver() const;
    double playGame(double betAmount, int numMines);
    void setBetAmt(double amount);
    double getBetAmt() const;
    double getProfit();
};

#endif // MINES_H
