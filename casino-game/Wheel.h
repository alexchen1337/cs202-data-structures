/* Alex Chen & Eric Chtilianov
5/5/2024
Wheel header
*/
#ifndef WHEEL_H
#define WHEEL_H

#include <vector>
#include <iostream>

class Wheel {
private:
    std::vector<double> multipliers;
    double betAmount;

public:
    Wheel();
    void setSections(int blankSections);
    void print() const;
    int spin();
    double playGame(double betAmount);
    void setBetAmt(double amount);
    double getMultiplier(int index) const;
    double getBetAmt() const;
    double getProfit();
};

#endif // WHEEL_H
