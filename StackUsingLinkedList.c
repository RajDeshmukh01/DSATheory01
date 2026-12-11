#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};

struct node* top = NULL;

void push(int data) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data = data;
    newNode->next = top;
    top = newNode;
    printf("Pushed %d onto the stack\n", data);
}

int pop() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }

    struct node* temp = top;
    int data = temp->data;
    top = top->next;
    free(temp);
    printf("Popped %d from the stack\n", data);
    return data;
}

int peek() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }

    printf("Top element: %d\n", top->data);
    return top->data;
}

void display() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }

    struct node* temp = top;
    printf("Stack elements: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice;
    int data;
    char doContinue;

    do {
        do {
            printf("\n=== Stack Menu ===\n");
            printf("1. Push\n");
            printf("2. Pop\n");
            printf("3. Peek\n");
            printf("4. Display\n");
            printf("5. Exit\n");
            printf("Choose: ");

            if (scanf("%d", &choice) != 1) {
                printf("Invalid input. Please enter a number.\n");
                while (getchar() != '\n');
                choice = -1;
                continue;
            }

            if (choice < 1 || choice > 5) {
                printf("Invalid choice. Please select 1 to 5.\n");
            }
        } while (choice < 1 || choice > 5);

        switch (choice) {
            case 1:
                printf("Enter element to push: ");
                while (scanf("%d", &data) != 1) {
                    printf("Invalid input. Please enter a valid integer.\n");
                    while (getchar() != '\n');
                    printf("Enter element to push: ");
                }
                push(data);
                break;

            case 2:
                pop();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting...\n");
                return 0;
        }

        do {
            printf("\nDo you want to continue? (y/n): ");
            scanf(" %c", &doContinue);

            if (doContinue != 'y' && doContinue != 'Y' && doContinue != 'n' && doContinue != 'N') {
                printf("Invalid input. Please enter y or n.\n");
            }
        } while (doContinue != 'y' && doContinue != 'Y' && doContinue != 'n' && doContinue != 'N');

    } while (doContinue == 'y' || doContinue == 'Y');

    printf("Goodbye!\n");
    return 0;
}
