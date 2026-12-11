#include <iostream>
using namespace std;

// Structure representing one queue node
struct QueueNode {
    int data;           // Stores the node value
    QueueNode* next;    // Points to the next node
};

// Pointers to the front and rear of the queue
QueueNode* front = nullptr;
QueueNode* rear = nullptr;

// Adds a node at the rear of the queue
void enqueue(int data)
{
    // Create a new node dynamically
    QueueNode* newNode = new QueueNode;

    newNode->data = data;
    newNode->next = nullptr;

    // If the queue is empty, both pointers point to the new node
    if (rear == nullptr)
    {
        front = rear = newNode;
    }
    else
    {
        // Connect the new node after the current rear
        rear->next = newNode;

        // Update rear to the new node
        rear = newNode;
    }
}

// Removes and returns the node at the front
QueueNode* dequeue()
{
    // Check whether the queue is empty
    if (front == nullptr)
    {
        cout << "Queue is empty" << endl;
        return nullptr;
    }

    // Store the current front node
    QueueNode* temp = front;

    // Move front to the next node
    front = front->next;

    // If the queue becomes empty, reset rear
    if (front == nullptr)
    {
        rear = nullptr;
    }

    // Return the removed node
    return temp;
}

int main()
{
    // Add elements to the queue
    enqueue(10);
    enqueue(20);
    enqueue(30);

    // Remove and display each element
    QueueNode* temp = dequeue();

    if (temp != nullptr)
    {
        cout << "Dequeued: " << temp->data << endl;
        delete temp;
    }

    temp = dequeue();

    if (temp != nullptr)
    {
        cout << "Dequeued: " << temp->data << endl;
        delete temp;
    }

    temp = dequeue();

    if (temp != nullptr)
    {
        cout << "Dequeued: " << temp->data << endl;
        delete temp;
    }

    // Try to remove an element from the empty queue
    temp = dequeue();

    if (temp != nullptr)
    {
        delete temp;
    }

    return 0;
}