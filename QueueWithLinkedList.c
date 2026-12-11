#include <stdio.h>
#include <stdlib.h>

struct queue{
    int data;
    struct queue* next;
};
struct queue* front = NULL; // front = start/head of the queue
struct queue* rear = NULL;  // rear = end/tail of the queue

void enqueue(int data) {
    struct queue* newNode = (struct queue*)malloc(sizeof(struct queue));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

struct queue* dequeue() {
    if (front == NULL) {
        printf("Queue is empty\n");
        return NULL;
    }
    struct queue* temp = front;
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    return temp;
}

void display() {
    if (front == NULL) {
        printf("Queue is empty\n");
        return;
    }

    struct queue* temp = front;
    printf("Queue elements: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice;
    int data;

    while (1) {
        printf("\n=== Queue Menu ===\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice. Please select 1 to 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                while (scanf("%d", &data) != 1) {
                    printf("Invalid input. Please enter a valid integer: ");
                    while (getchar() != '\n');
                }
                enqueue(data);
                break;

            case 2: {
                struct queue* temp = dequeue();
                if (temp != NULL) {
                    printf("Dequeued: %d\n", temp->data);
                    free(temp);
                }
                break;
            }

            case 3:
                display();
                break;

            case 4:
                while (front != NULL) {
                    struct queue* temp = dequeue();
                    free(temp);
                } 
                printf("Exiting...\n");
                return 0;
        }
    }
}
