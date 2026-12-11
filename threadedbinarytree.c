#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    int leftThread;
    int rightThread;
};

struct Node* root = NULL;

int insertNode(int value) {
    struct Node* current = root;
    struct Node* parent = NULL;

    while (current != NULL) {
        if (value == current->data) {
            return 0;
        }

        parent = current;
        if (value < current->data) {
            if (current->leftThread) {
                break;
            }
            current = current->left;
        } else {
            if (current->rightThread) {
                break;
            }
            current = current->right;
        }
    }

    struct Node* newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        return -1;
    }
    newNode->data = value;
    newNode->leftThread = 1;
    newNode->rightThread = 1;

    if (parent == NULL) {
        newNode->left = NULL;
        newNode->right = NULL;
        root = newNode;
    } else if (value < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->left = newNode;
        parent->leftThread = 0;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->right = newNode;
        parent->rightThread = 0;
    }

    return 1;
}

struct Node* searchNode(int value) {
    struct Node* current = root;

    while (current != NULL) {
        if (current->data == value) {
            return current;
        }
        if (value < current->data) {
            if (current->leftThread) {
                return NULL;
            }
            current = current->left;
        } else {
            if (current->rightThread) {
                return NULL;
            }
            current = current->right;
        }
    }
    return NULL;
}

struct Node* leftmostNode(struct Node* node) {
    while (node != NULL && !node->leftThread) {
        node = node->left;
    }
    return node;
}

void inorderTraversal(void) {
    struct Node* current = leftmostNode(root);

    while (current != NULL) {
        printf("%d ", current->data);
        if (current->rightThread) {
            current = current->right;
        } else {
            current = leftmostNode(current->right);
        } 
    }
    printf("\n");
}

void freeTree(void) {
    struct Node* current = leftmostNode(root);

    while (current != NULL) {
        struct Node* next;
        if (current->rightThread) {
            next = current->right;
        } else {
            next = leftmostNode(current->right);
        }
        free(current);
        current = next;
    }
    root = NULL;
}

int main(void) {
    int choice;
    int value;
    int result;

    do {
        printf("\n--- Threaded Binary Search Tree ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Inorder Traversal\n");
        printf("4. Exit\n");
        
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Enter a number from 1 to 4.\n");
            while (getchar() != '\n' && !feof(stdin)) {
            }
            continue;
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice. Enter a number from 1 to 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    while (getchar() != '\n' && !feof(stdin)) {
                    }
                    break;
                }
                result = insertNode(value);
                if (result == 1) {
                    printf("Value inserted.\n");
                } else if (result == 0) {
                    printf("Duplicate value %d is not allowed.\n", value);
                } else {
                    printf("Memory allocation failed. Value was not inserted.\n");
                }
                break;

            case 2:
                printf("Enter value to search: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    while (getchar() != '\n' && !feof(stdin)) {
                    }
                    break;
                }
                if (searchNode(value) == NULL) {
                    printf("Value not found.\n");
                } else {
                    printf("Value found.\n");
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("Inorder Traversal: ");
                    inorderTraversal();
                }
                break;

            case 4:
                printf("Exiting.\n");
                break;
        }
    } while (choice != 4);

    freeTree();
    return 0;
}
