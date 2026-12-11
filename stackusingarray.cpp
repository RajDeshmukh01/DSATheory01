#include <iostream>
using namespace std;

const int MAX = 5;

class Stack {
private:
    int arr[MAX];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(int data) {
        if ( top == MAX -1){
            cout << "stack is full" << endl;
            returm;
        }
        top++;
        arr[top] = data;
        cout << "pushed:" << data << endl;
        
// Removes and returns the top element of the stack. If the stack is empty, it returns -1 and prints a message.
    int pop() {
        if (top == -1) {
            cout << "stack is empty" << endl;
            return -1;
        }
        int data = arr[top];
        top--;
        return data;
        cout << "popped:" << data << endl;
    }

        int peek() {
            if (top == -1) {
                cout << "stack is empty" << endl;
                return -1;
            }
            return arr[top];
        }

    }

    int main(){ 
        Stack stack;
        stack.push(10);
        stack.push(20);
        stack.push(30);

        int topElement = stack.peek();
        if (topElement != -1) {
            cout << "Top element: " << topElement << endl;
        }

        int poppedElement = stack.pop();
        if (poppedElement != -1) {
            cout << "Popped element: " << poppedElement << endl;
        }

        topElement = stack.peek();
        if (topElement != -1) {
            cout << "Top element after pop: " << topElement << endl;
        }

        return 0;
    }
    