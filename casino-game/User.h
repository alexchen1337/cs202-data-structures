/* Alex Chen & Eric Chtilianov
5/5/2024
User header
*/
#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class User {
private:
    std::string name;
    double money;
    int gamesPlayed;

public:
    User(const std::string& name = "Guest", double initialMoney = 0);
    double getMoney() const;
    std::string getName() const;
    void print() const;
    void updateMoney(double amount);
};

#endif // USER_H
