#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int queue[MAX];
int front = -1;
int rear = -1;
void enqueue(int data) {
    if((rear == MAX - 1) && (front == 0)) {
        printf("Queue is full\n");
        return;
    }
    if(front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    queue[rear] = data;
}

void dequeue() {
    if(front == -1) {
        printf("Queue is empty\n");
        return;
    }
    int data = queue[front];
    if(front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
    printf("Dequeued: %d\n", data);
}
int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);

    dequeue();
    dequeue();
    dequeue();

    dequeue(); 
    return 0;
}
