#include <iostream>
#include <vector>
struct Node{
    int data; // node holds an int
    Node *next;

    Node(int x){
        data = x;
        next = nullptr; // next is null, end of list unless otherwise specified
    }
};

class List {
    private:
        Node* head;
    public:
        List();
        ~List();
        bool empty();
        void print();
        int nodeCount();
        void append(const int&);
        void reverseList();
        List addList(const List&);
};
