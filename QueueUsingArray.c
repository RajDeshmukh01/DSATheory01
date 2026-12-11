#include <stdio.h>
#include <stdlib.h>
#define MAX 5
int queue[MAX];
int front = -1;
int rear = -1;
int count = 0;

void enqueue(int data) {
    if(count == MAX) {
        printf("queue filled");
        return;
    }
    if(front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    queue[rear] = data;
    count++;
    printf("Added: %d\n", data);
}

int dequeue() {
    if(front == -1) {
        printf("queue is empty\n");
        return -1;
    }
    int data = queue[front];
    front = (front + 1) % MAX;
    count--;
    if(count == 0) {
        front = -1;
        rear = -1;
    }
    printf("removed: %d\n", data);
    return data;
}

void display() {
    if(count == 0) {
        printf("queue is empty\n");
        return;
    }

    printf("queue elements: ");
    for(int i = 0; i < count; i++) {
        printf("%d ", queue[(front + i) % MAX]);
    }
    printf("\n");
}

int main() {
    int choice;
    int data;

    while(1) {
        printf("\n  Menu \n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Choose an option: ");

        if(scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while(getchar() != '\n');
            continue;
        }

        if(choice < 1 || choice > 4) {
            printf("Invalid choice. Please select 1 to 4.\n");
            continue;
        }

        switch(choice) {
            case 1:
                printf("Enter value to enqueue: ");
                while(scanf("%d", &data) != 1) {
                    printf("Invalid input. Please enter a valid integer: ");
                    while(getchar() != '\n');
                }
                enqueue(data);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting...\n");
                return 0;
        }
    }
}