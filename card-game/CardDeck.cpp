// Alex Chen
// CardDeck.cpp for the functions/operators used for the simplified Blackjack game
#include "CardDeck.h"

#include <iostream>
#include <vector>
#include <algorithm>

CardDeck::CardDeck( int deckSize )  { // inspired by the holy Dr. Scott Emirich
  size = ( deckSize > 0 ? deckSize : 10 ); // validate deckSize

  deck = new int[ size ]; // create space for pointer-based array

  for ( int i = 0; i < size; i++ )
    deck[i] = i; 

} // end Array default constructor

CardDeck::~CardDeck(){ // destructor
    delete[] deck;
}
CardDeck::CardDeck(const CardDeck &deckToCopy )  : size(deckToCopy.size)  { //copy constructor, inspired by the holy Dr. Scott Emirich, copy constructor

  deck = new int[size]; // create space for pointer-based array

  for ( int i = 0; i < size; i++ )
    deck[i] = deckToCopy.deck[i]; // copy into object

}  
const CardDeck &CardDeck::operator=( const CardDeck &right ) { //assignment constructor, inspired by the holy Dr. Scott Emirich, copy constructor

  if ( &right != this ) { // avoid self-assignment

    if ( size != right.size ) {
      
      delete [] deck; // release space
      size = right.size; // resize this object
      deck = new int[ size ]; // create space for array copy
    
    } // end inner if

    for ( int i = 0; i < size; i++ )	
      deck[ i ] = right.deck[ i ]; // copy array into object
  
  } 

  return (*this); // enables x = y = z, for example

} // end function operator=
bool CardDeck::operator==( const CardDeck &right ) const  { // equality operator, inspired by the holy Dr. Scott Emirich, assignment operator

  // arrays must have same # of elements to be equal
  if ( size != right.size )
    return false; 

  // all elements must be equal
  for ( int i = 0; i < size; i++ )
    if ( deck[ i ] != right.deck[ i ] )
      return false; 

  return (true); // Arrays are equal

} // end function operator==
int CardDeck::getSize(){
    return size;
}

void CardDeck::shuffle(){
    std::vector<int> randDeck(deck, deck + size); //https://stackoverflow.com/questions/39555465/stl-vector-initialization-with-two-arguments
    std::random_shuffle(randDeck.begin(), randDeck.end());
    for (int i = 0; i < size; i++){
        deck[i] = randDeck[i]; // Assigning deck cards to random values
    }
}

// Prints deck
void CardDeck::printDeck(){
    for (int i = 0; i < size; i++){ // Looping through the deck and printing out each element
        std::cout << deck[i] << " ";
    }
    std::cout << std::endl;
}
int CardDeck::deal(){
    if (size > 0){
        size--; // decrement size so you know when to open a new deck
        int index = deck[size];
        return index % 13; // returns card index in the range 0-12, where 0 is Ace
    } else {
        return -1;
    }
}
int CardDeck::getValue(int index) {
    if (index == 0) return 11; // ace
    if (index >= 10) return 10; // face cards (Jack, Queen, King)
    return index + 1; // numeric cards 1-9
}

