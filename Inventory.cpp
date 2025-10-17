#include "Inventory.h"
#include <iostream>

// Constructor
Inventory::Inventory() : head(nullptr) {
    //Initialize an empty inventory
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    // Delete all Book objects to prevent memory leaks
    Node* tempNode = head; //start at beginning of list
    while (tempNode != nullptr) { //loop until end of list
        Node* nextNode = tempNode->next; //save new node before deleting current one
        delete tempNode->data; //delete book object
        delete tempNode; //delete the Node
        tempNode = nextNode; //move to next node
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) { //check if invalid
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    Node* newNode = new Node(bookPtr); //create new node to store pointer

    //If empty or new book title comes before first book, insert at beginning
    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head; //point new node to old node
        head = newNode; //make new first node
        std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
        return;
    }

    //Find correct position in list
    Node* tempNode = head; //start from beginning
    while (tempNode->next && tempNode->next->data->getTitle() < bookPtr->getTitle()) {
        tempNode = tempNode->next; // move to next node
    }

    //Insert new node in correct position
    newNode->next = tempNode->next; //
    tempNode->next = newNode;

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}


// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) { //if there is no books
        std::cout << "No books in inventory. \n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    int count = 0; //start count at 0
    Node* tempNode = head; //start from beginning
    //loop through all nodes
    while (tempNode) {
        ++count;
        std::cout << "Book #" << count << ":\n";
        tempNode->data->displayInfo(); //display info from book object
        tempNode = tempNode->next; //move to next node
    }
    std::cout << "\n";
}


// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    if (head == nullptr) { //if list is empty
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }

    //Remove first node
    if (head->data->getTitle() == title) {
        Node* tempNode = head; //save current head
        head = head->next; //move head to next node
        std::cout << "Removing book: " << tempNode->data->getTitle() << "\n";
        delete tempNode->data; //delete book object
        delete tempNode; //delete node
        return;
    }
    //search list
    Node* tempNode = head; //start at beginning
    while (tempNode->next && tempNode->next->data->getTitle() != title) {
        tempNode = tempNode->next; //move through list
    }

    if (tempNode->next) {
        Node* deleteNode = tempNode->next; //store node to delete
        tempNode->next = deleteNode->next; //skip over node
        std::cout << "Removing book: " << deleteNode->data->getTitle() << "\n";
        delete deleteNode->data; //delete book object
        delete deleteNode; //delete node
    }
    else {
        std::cout << "Book '" << title << "' not found in inventory.\n";
    }
}


// Count number of books in inventory
int Inventory::getBookCount() const {
    int count = 0; //start count at 0
    Node* tempNode = head; //start at beginning
    //loop until the end of list
    while (tempNode) {
        ++count;
        tempNode = tempNode->next; //move to next node
    }
    return count; //return final count
}


// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* tempNode = head; //start at beginning
    //loop through list
    while (tempNode) {
        if (tempNode->data->getTitle() == title) { //if title matches
            return tempNode->data; //return book pointer
        }
        tempNode = tempNode->next; //move to next node
    }
    return nullptr;
}


// Check if inventory is empty
bool Inventory::isEmpty() const {
    if (head == nullptr) {
        return true;
    }
    return false;
}
