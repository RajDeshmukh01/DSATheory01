#include <iostream>
using namespace std;

// Structure representing one node in the linked list
struct Node {
    int data;       // Stores the node's value
    Node* next;     // Points to the next node
};

// Pointer to the first node in the linked list
Node* head = nullptr;

// Inserts a new node at position n
void insert(int data, int n)
{
    // Create a new node dynamically
    Node* temp1 = new Node;

    // Store the data in the new node
    temp1->data = data;
    temp1->next = nullptr;

    // Insert the new node at the beginning
    if (n == 1)
    {
        temp1->next = head;  // New node points to the old first node
        head = temp1;        // Update head to the new node
        return;
    }

    // Traverse to the node before position n
    Node* temp2 = head;

    for (int i = 0; i < n - 2; i++)
    {
        temp2 = temp2->next;
    }

    // Connect the new node to the list
    temp1->next = temp2->next;
    temp2->next = temp1;
}

// Prints all values in the linked list
void print()
{
    // Start traversal from the first node
    Node* temp = head;

    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;  // Move to the next node
    }

    cout << endl;
}

int main()
{
    // Start with an empty linked list
    head = nullptr;

    // Insert values at different positions
    insert(2, 1);  // List: 2
    insert(3, 2);  // List: 2 -> 3
    insert(4, 1);  // List: 4 -> 2 -> 3
    insert(5, 2);  // List: 4 -> 5 -> 2 -> 3

    // Display the linked list
    print();

    // Release allocated memory
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}