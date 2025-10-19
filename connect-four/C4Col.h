// Alex Chen
// Header file for C4Col.cpp
#include <iostream>

class C4Col {
    private:
        int numDiscs; // number of discs
        int maxDiscs; // always 6
        char discs[6];

    public:
        C4Col(); // default constructor
        int isFull(); // returns when full column
        char getDisc(int); // given position, return disc at the position
        int getMaxDiscs(); // returns maxDiscs
        void addDisc(char); // adds character to top of column
};
