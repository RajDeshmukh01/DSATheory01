#include <iostream>
using namespace std;

// Structure representing one linked-list node
struct Node {
    int data;       // Stores node data
    Node* next;     // Points to the next node
};

// Pointer to the first node
Node* head = nullptr;

// Inserts a node at the beginning
void Insert(int data)
{
    Node* temp1 = new Node;

    temp1->data = data;
    temp1->next = head;
    head = temp1;
}

// Prints all nodes
void print()
{
    Node* temp = head;

    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }

    cout << endl;
}

// Reverses the linked list
Node* reverse(Node* head)
{
    Node* previous = nullptr;
    Node* current = head;
    Node* next = nullptr;

    while (current != nullptr)
    {
        // Save the next node before changing the link
        next = current->next;

        // Reverse the current node's link
        current->next = previous;

        // Move previous to the current node
        previous = current;

        // Move current to the next node
        current = next;
    }

    // Previous becomes the new head
    return previous;
}

int main()
{
    // Insert nodes into the list
    Insert(2);
    Insert(3);
    Insert(4);
    Insert(5);

    print();

    // Reverse the list and update head
    head = reverse(head);

    print();

    return 0;
}