#include <iostream>
using namespace std;

// Structure representing one stack node
struct Node {
    int data;       // Stores the node value
    Node* next;     // Points to the next node
};

// Pointer to the top node of the stack
Node* top = nullptr;

// Adds a new node to the top of the stack
void push(int data)
{
    // Create a new node dynamically
    Node* newNode = new Node;

    // Store the data
    newNode->data = data;

    // Link the new node to the previous top node
    newNode->next = top;

    // Make the new node the top node
    top = newNode;
}

// Removes and returns the top value
int pop()
{
    // Check whether the stack is empty
    if (top == nullptr)
    {
        cout << "Stack is empty" << endl;
        return -1; // Indicates that no value was available
    }

    // Store the current top node
    Node* temp = top;

    // Move top to the next node
    top = top->next;

    // Store the value before deleting the node
    int data = temp->data;

    // Release the removed node's memory
    delete temp;

    // Return the removed value
    return data;
}

int main()
{
    // Push values onto the stack
    push(10);
    push(20);
    push(30);

    // Pop and display values
    int data = pop();
    if (data != -1)
        cout << "Popped: " << data << endl;

    data = pop();
    if (data != -1)
        cout << "Popped: " << data << endl;

    data = pop();
    if (data != -1)
        cout << "Popped: " << data << endl;

    // Try to pop from an empty stack
    data = pop();
    if (data != -1)
        cout << "Popped: " << data << endl;

    return 0;
}