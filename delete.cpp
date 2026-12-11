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

// Deletes the node at position n
void deleteNode(int n)
{
    Node* temp1 = head;

    // Delete the first node
    if (n == 1)
    {
        head = temp1->next;
        delete temp1;
        return;
    }

    // Move temp1 to the node before position n
    for (int i = 0; i < n - 2; i++)
    {
        temp1 = temp1->next;
    }

    // Store the node to be deleted
    Node* temp2 = temp1->next;

    // Skip the node being deleted
    temp1->next = temp2->next;

    // Release its memory
    delete temp2;
}

int main()
{
    // Insert nodes into the list
    Insert(2);
    Insert(3);
    Insert(4);
    Insert(5);

    print();

    int n;
    cout << "Enter a position to delete: ";
    cin >> n;

    deleteNode(n);
    print();

    return 0;
}
