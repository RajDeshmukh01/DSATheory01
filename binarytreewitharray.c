#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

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

/* User guides the path: at each node choose left or right */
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
    while (1) {
        char choice;
        struct Node** slot;   /* points at current->left or current->right */
        const char* side;

        printf("At node %d: add to (l)eft or (r)ight? ", current->data);
        if (scanf(" %c", &choice) != 1) {
            free(newNode);
            return root;
        }
        clearInputBuffer();

        if (choice == 'l' || choice == 'L') {
            slot = &current->left;
            side = "left";
        } else if (choice == 'r' || choice == 'R') {
            slot = &current->right;
            side = "right";
        } else {
            printf("Please type l or r.\n");
            continue;
        }

        if (*slot == NULL) {
            *slot = newNode;
            nodeCount++;
            printf("%d added to the %s of %d.\n", value, side, current->data);
            return root;
        }
        printf("The %s of %d is already %d, moving there...\n",
               side, current->data, (*slot)->data);
        current = *slot;
    }
}

/* Root -> Left -> Right */
void preorder(struct Node* root) {
    struct Node* stack[MAX];
    int top = 0;
    stack[top++] = root;

    while (top > 0) {
        struct Node* cur = stack[--top];
        printf("%d ", cur->data);
        /* push right first so left pops first */
        if (cur->right != NULL) stack[top++] = cur->right;
        if (cur->left != NULL) stack[top++] = cur->left;
    }
}

/* Left -> Root -> Right */
void inorder(struct Node* root) {
    struct Node* stack[MAX];
    int top = 0;
    struct Node* cur = root;

    while (cur != NULL || top > 0) {
        while (cur != NULL) {        /* dive left */
            stack[top++] = cur;
            cur = cur->left;
        }
        cur = stack[--top];
        printf("%d ", cur->data);
        cur = cur->right;
    }
}

/* Left -> Right -> Root (two stacks: build reverse postorder, then flip) */
void postorder(struct Node* root) {
    struct Node* in[MAX];
    struct Node* out[MAX];
    int inTop = 0;
    int outTop = 0;
    in[inTop++] = root;

    while (inTop > 0) {
        struct Node* cur = in[--inTop];
        out[outTop++] = cur;
        if (cur->left != NULL) in[inTop++] = cur->left;
        if (cur->right != NULL) in[inTop++] = cur->right;
    }
    while (outTop > 0) {
        printf("%d ", out[--outTop]->data);
    }
}

/* O(1)-space free: rotate right until no left children, then free along the right spine */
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
                case 3:
                case 4:
                    if (root == NULL) {
                        printf("Tree is empty.\n");
                        break;
                    }
                    if (choice == 2) {
                        printf("Preorder: ");
                        preorder(root);
                    } else if (choice == 3) {
                        printf("Inorder: ");
                        inorder(root);
                    } else {
                        printf("Postorder: ");
                        postorder(root);
                    }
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