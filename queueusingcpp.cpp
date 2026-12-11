#include <iostream>
using namespace std;

const int MAX = 5;

class Queue {
private:
    int arr[MAX];
    int front;
    int rear;

public:
    Queue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() const {
        return front == -1;
    }

    bool isFull() const {
        return rear == MAX - 1;
    }

    void enqueue(int data) {
        if (isFull()) {
            cout << "Queue is full" << endl;
            return;
        }

        if (isEmpty()) {
            front = 0;
        }

        rear++;
        arr[rear] = data;
        cout << "Enqueued: " << data << endl;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return -1;
        }
         if (front == rear) {
            // Queue has only one element, reset to empty state
            int value = arr[front];
            front = -1;
            rear = -1;
            cout << "Dequeued: " << value << endl;
            return value;
    }

        cout << "Dequeued: " << value << endl;
        return value;
    }

    int peek() const {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return arr[front];
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return;
        }

        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    Queue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    q.display();

    cout << "Front: " << q.peek() << endl;

    q.dequeue();
    q.display();

    return 0;
}