// Alex Chen
// Column class
#include "C4Col.h"
#include <vector>

C4Col::C4Col(){
    numDiscs = 0;
    maxDiscs = 6;
    for(int i = 0; i < maxDiscs; i++) { // Iterate through discs and set ' ' for every elemnent
        discs[i] = ' ';
    }
}

int C4Col::isFull(){
    return numDiscs == maxDiscs;
}

char C4Col::getDisc(int i){
    if (i >= 0 || i < maxDiscs){
        return discs[i];
    }
    else{
        std::cerr << "Invalid input" << std::endl;;
        return '\0'; // referenced for returning null char https://condor.depaul.edu/jmorgan1/215.lecture5b.out.html#:~:text=C%2B%2B%20uses%20a%20marker%2C%20the,the%20end%20of%20the%20string.
    }
}

int C4Col::getMaxDiscs(){
    return maxDiscs;
}

void C4Col::addDisc(char turn){
    if (isFull()) {
        std::cerr << "Invalid input." << std::endl;
    } else {
        discs[numDiscs++] = turn;
    }
}
