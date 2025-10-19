// Alex Chen
// Lab 04: Adding List-Based Integers

#include "list.h"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    string line;
    
    while (getline(cin, line)) { // Goes through the input line by line
        istringstream sin(line);
        string num1, num2;
        sin >> num1 >> num2; // Read numbers as strings

        List list1, list2; // Creating two lists to store digits

        // Converts first string number to list
        for (size_t i = 0; i < num1.length(); i++){
            char digit = num1[i];
            int num = digit - '0'; //https://sentry.io/answers/char-to-int-in-c-and-cpp/#:~:text=C%20and%20C%2B%2B%20store%20characters,the%20value%20of%20'0'%20.
            list1.append(num);
        }
        // Converts second string number to list
        for (size_t i = 0; i < num2.length(); i++){
            char digit = num2[i];
            int num = digit - '0'; // Cited above for how to turn chars into ints
            list2.append(num);
        }
        List sumList = list1.addList(list2);
        sumList.reverseList(); // Reverse list to print in MSB -> LSB
        sumList.print(); // Print the sum list
        sumList.reverseList(); // Reverse list back so there is no modification of list
        cout << endl;
    }
}


