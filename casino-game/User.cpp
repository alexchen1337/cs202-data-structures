/* Alex Chen & Eric Chtilianov
5/5/2024
User class and methods
*/
#include "User.h"

User::User(const std::string& name, double initialMoney) {
        this->name = name;       // Assign the name passed as a parameter to the class member
        this->money = initialMoney; // Assign the initial money passed as a parameter to the class member
        this->gamesPlayed = 0;  // Initialize gamesPlayed to 0
    }
double User::getMoney() const { // getter for money
    return money;
}

std::string User::getName() const { // gets name of user 
    return name;
}

void User::print() const { // prints user info
    std::cout << "User: " << name << ", Games Played: " << gamesPlayed << ", Total Money: $" << money << std::endl;
}

void User::updateMoney(double amount) { // updates money and games played
    money += amount;
    gamesPlayed++;
}

