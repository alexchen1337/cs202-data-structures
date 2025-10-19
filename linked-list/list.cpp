// Alex Chen
// list.cpp, creates all the functions/constructor/destructor to create/modify linked lists
#include "list.h"

// Consutrctor
List::List(){
    head = nullptr;
}

// Destructor
List::~List(){
    Node* currentNode = head;
    while (currentNode != nullptr){ // Loop through list
        Node* nextNode = currentNode->next; // Set the next node equal to what the current one is pointing to
        delete currentNode; // Delete current node
        currentNode = nextNode; // Set current node equal to what it was pointing to before being deleted
    }
}
// Function to see if empty
bool List::empty(){
    if (head == nullptr) return true;
    else return false;
}

// Function to reverse linked list (learned this method from LeetCode)
void List::reverseList(){
    Node *currentNode = head, *previous = nullptr, *next = nullptr;
    while (currentNode != nullptr){
        next = currentNode->next; // Sets next equal to what currentNode points to
        currentNode->next = previous; // Makes currentNode point to previous node, where the head will now point to null
        previous = currentNode; // Previous node is now set to the currentNode so we can iterate through the linked list
        currentNode = next; // currentNode set to where next is to iterate
    }
    head = previous; // head is now at the end of the linked list, reversing it
}

// Function that prints a list
void List::print(){
    Node* currentNode = head;
    while (currentNode != nullptr){
        std::cout << currentNode->data;
        currentNode = currentNode->next; // points to the next node to print it out
    }
}

// Returns the amount of nodes in a list
int List::nodeCount(){
    int count = 0; // add a counter variable
    Node* currentNode = head;
    while (currentNode != nullptr){
        count++; // If there is a value in node, add to counter
        currentNode = currentNode->next; // Assign currentNode to point to the next node, to iterate
    }
    return count;
}

// Adds an integer to the beginning of a linked list
void List::append(const int &num){
    Node* nodeToAdd = new Node(num);
    nodeToAdd->next = head; // Sets the new node pointing to the head
    head = nodeToAdd; // head is now "noteToAdd"
}

// Adds two lists together
List List::addList(const List& secList){
    List resultList;
    // Start at the heads of each list
    Node* currentNode1 = this->head;
    Node* currentNode2 = secList.head;
    int carry = 0;  // Get carry variable to help handle when numbers equal 10 or above

    while (currentNode1 != nullptr || currentNode2 != nullptr){ // Traverse through each list
        int sum = carry; // Start with the carry amount from previous loop

        if (currentNode1 != nullptr){ // if the first list isn't traversed, add current node to sum
            sum += currentNode1->data;
            currentNode1 = currentNode1->next; // Move to next node
        }
        if (currentNode2 != nullptr){ // same logic as above for first list
            sum += currentNode2->data;
            currentNode2 = currentNode2->next; // Move to next node
        }

        carry = sum / 10; // Update carry
        sum = sum % 10; // Current digit is in ones place of sum
        resultList.append(sum); // Append the ones place of sum
    }

    if (carry > 0){ // If there is a carry, append it to the result list
        resultList.append(carry);
    }

    resultList.reverseList(); // Reverse so the order is LSB -> MSB
    return resultList;
}
