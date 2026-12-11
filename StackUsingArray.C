#include <stdio.h>
#include <stdlib.h>

#define MAX 5


struct Stack {
    int arr[MAX];
    int top;
};

void initStack(struct Stack *s) {
    s->top = -1;
}

int isFull(struct Stack *s) {
    return s->top == MAX - 1;
}

int isEmpty(struct Stack *s) {
    return s->top == -1;
}

void push(struct Stack *s, int data) {
    if (isFull(s)) {
        printf("Stack is full. Cannot push %d.\n", data);
        return;
    }

    s->top++;
    s->arr[s->top] = data;
    printf("Pushed %d onto the stack.\n", data);
}

int pop(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty.\n");
        return -1;
    }

    int data = s->arr[s->top];
    s->top--;
    printf("Popped %d from the stack.\n", data);
    return data;
}

int peek(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty.\n");
        return -1;
    }

    printf("Top element: %d\n", s->arr[s->top]);
    return s->arr[s->top];
}

void display(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Stack elements: ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->arr[i]);
    }
    printf("\n");
}

int main() {
    struct Stack stack;
    initStack(&stack);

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
                push(&stack, data);
                break;

            case 2:
                pop(&stack);
                break;

            case 3:
                peek(&stack);
                break;

            case 4:
                display(&stack);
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