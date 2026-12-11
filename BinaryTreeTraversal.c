#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct stackNode {
    struct Node* treeNode;
    struct stackNode* next;
};

struct Stack {
    struct stackNode* top;
};

int push(struct Stack* stack, struct Node* treeNode) {
    struct stackNode* newNode = (struct stackNode*)malloc(sizeof(struct stackNode));
    if (newNode == NULL) {
        printf("Memory allocation failed while pushing onto the stack.\n");
        return 0;
    }
    newNode->treeNode = treeNode;
    newNode->next = stack->top;
    stack->top = newNode;
    return 1;
}

struct Node* pop(struct Stack* stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    struct stackNode* temp = stack->top;
    struct Node* treeNode = temp->treeNode;
    stack->top = temp->next;
    free(temp);
    return treeNode;
}

void clearStack(struct Stack* stack) {
    while (stack->top != NULL) {
        struct stackNode* temp = stack->top;
        stack->top = temp->next;
        free(temp);
    }
}

int nodeCount = 0;

void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

struct Node* createNode(int value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct Node* addNode(struct Node* root, int value) {
    if (nodeCount >= MAX) {
        printf("Tree is full. Maximum number of nodes is %d.\n", MAX);
        return root;
    }

    struct Node* newNode = createNode(value);
    if (newNode == NULL) {
        return root;
    }

    if (root == NULL) {
        nodeCount++;
        printf("%d added as root.\n", value);
        return newNode;
    }

    struct Node* current = root;
    int added = 0;
    while (!added) {
        char choice;

        printf("At node %d: add to (l)eft or (r)ight? ", current->data);
        if (scanf(" %c", &choice) != 1) {
            free(newNode);
            return root;
        }
        clearInputBuffer();

        if (choice == 'l' || choice == 'L') {
            if (current->left == NULL) {
                current->left = newNode;
                nodeCount++;
                printf("%d added to the left of %d.\n", value, current->data);
                added = 1;
                continue;
            }
            printf("Left of %d is already %d, moving there...\n",
            current->data, current->left->data);
            current = current->left;
        } else if (choice == 'r' || choice == 'R') {
            if (current->right == NULL) {
                current->right = newNode;
                nodeCount++;
                printf("%d added to the right of %d.\n", value, current->data);
                added = 1;
                continue;
            }
            printf("Right of %d is already %d, moving there...\n",
            current->data, current->right->data);
            current = current->right;
        } else {
            printf("Please type l or r.\n");
        }
    }
    return root;
}

void preorder(struct Node* root) {
    struct Stack stack = {NULL};
    push(&stack, root);
    if (!push(&stack, root)) {
        return;
    }
    while (stack.top != NULL) {
        struct Node* current = pop(&stack);
        printf("%d ", current->data);
        if (current->right != NULL) {
            if (!push(&stack, current->right)) {
                clearStack(&stack);
                return;
            }
        }
        if (current->left != NULL) {
            if (!push(&stack, current->left)) {
                clearStack(&stack);
                return;
            }
        }
    }
}

void inorder(struct Node* root) {
    struct Stack stack = {NULL};
    struct Node* current = root;

    while (current != NULL || stack.top != NULL) {
        while (current != NULL) {
            if (!push(&stack, current)) {
                clearStack(&stack);
                return;
            }
            current = current->left;
        }
        current = pop(&stack);
        printf("%d ", current->data);
        current = current->right;
    }
}

void postorder(struct Node* root) {
    struct Stack firstStack = {NULL};
    struct Stack secondStack = {NULL};

    if (!push(&firstStack, root)) {
        return;
    }
    while (firstStack.top != NULL) {
        struct Node* current = pop(&firstStack);
        if (!push(&secondStack, current)) {
            clearStack(&firstStack);
            clearStack(&secondStack);
            return;
        }

        if (current->left != NULL) {
            if (!push(&firstStack, current->left)) {
                clearStack(&firstStack);
                clearStack(&secondStack);
                return;
            }
        }
        if (current->right != NULL) {
            if (!push(&firstStack, current->right)) {
                clearStack(&firstStack);
                clearStack(&secondStack);
                return;
            }
        }
    }

    while (secondStack.top != NULL) {
        struct Node* current = pop(&secondStack);
        printf("%d ", current->data);
    }
}

void freeTree(struct Node* root) {
    while (root != NULL) {
        if (root->left != NULL) {
            struct Node* left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            struct Node* right = root->right;
            free(root);
            root = right;
        }
    }
}

int main(void) {
    struct Node* root = NULL;
    int choice;
    int value;
    char doContinue;
    int validChoice;

    do {
        printf("\n--- Binary Tree Menu ---\n");
        printf("1. Add node\n");
        printf("2. Preorder traversal\n");
        printf("3. Inorder traversal\n");
        printf("4. Postorder traversal\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        validChoice = 1;
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                break;
            }
            clearInputBuffer();
            printf("Invalid input. Please enter a number.\n");
            validChoice = 0;
        } else {
            clearInputBuffer();
        }

        if (validChoice && (choice < 1 || choice > 5)) {
            printf("Invalid choice. Enter a number from 1 to 5.\n");
        } else if (validChoice) {
            switch (choice) {
                case 1:
                    printf("Enter value: ");
                    if (scanf("%d", &value) != 1) {
                        if (feof(stdin)) {
                            freeTree(root);
                            return 0;
                        }
                        clearInputBuffer();
                        printf("Invalid input. Please enter a number.\n");
                        break;
                    }
                    clearInputBuffer();
                    root = addNode(root, value);
                    break;
                case 2:
                    if (root == NULL) {
                        printf("Tree is empty.\n");
                        break;
                    }
                    printf("Preorder: ");
                    preorder(root);
                    printf("\n");
                    break;
                case 3:
                    if (root == NULL) {
                        printf("Tree is empty.\n");
                        break;
                    }
                    printf("Inorder: ");
                    inorder(root);
                    printf("\n");
                    break;
                case 4:
                    if (root == NULL) {
                        printf("Tree is empty.\n");
                        break;
                    }
                    printf("Postorder: ");
                    postorder(root);
                    printf("\n");
                    break;
                case 5:
                    freeTree(root);
                    printf("Goodbye!\n");
                    return 0;
            }
        }

        do {
            printf("\nDo you want to continue? (y/n): ");
            if (scanf(" %c", &doContinue) != 1) {
                freeTree(root);
                return 0;
            }
            clearInputBuffer();
            if (doContinue != 'y' && doContinue != 'Y' &&
                doContinue != 'n' && doContinue != 'N') {
                printf("Incorrect input. Please enter y or n.\n");
            }
        } while (doContinue != 'y' && doContinue != 'Y' &&
                 doContinue != 'n' && doContinue != 'N');
    } while (doContinue == 'y' || doContinue == 'Y');
    freeTree(root);
    printf("\nGoodbye!\n");
    return 0;
}
