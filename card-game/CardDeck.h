// Alex Chen
// CardDeck.h for the functions/operators used for the simplified Blackjack game
#ifndef CARDDECK_H
#define CARDDECK_H

class CardDeck {
private:
    int *deck;
    int size;

public:
    CardDeck(int=52);
    ~CardDeck();
    CardDeck(const CardDeck &other); // Copy Constructor
    const CardDeck &operator=(const CardDeck &); // assignment operator
    bool operator==(const CardDeck &) const; // equality Operator
    int getSize();
    void shuffle();
    void printDeck();
    int deal();
    int getValue(int);
};

#endif

