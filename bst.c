#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};
struct Node* root = NULL;

struct Node* addNode(struct Node* root, int data) {
    struct Node** traversal = &root;


    while (*traversal != NULL ) {
         
        if(data > 100 && data < 200){
            traversal = &(*traversal)->left;
        }
        else if(data > 500 && data < 600){
            traversal = &(*traversal)->right;
        }
        else if (data == (*traversal)->data) {
            printf("Duplicate value %d not allowed.\n", data);
            return root;
        }
        else if (data < (*traversal)->data) {
            traversal = &(*traversal)->left;
        } else  {
            traversal = &(*traversal)->right;
        }
    }

    struct Node* newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return root;
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    *traversal = newNode;
    return root;
}

struct Node* searchNode(struct Node* root, int key) {
    struct Node* current = root;

    while (current != NULL) {
        if (key == current->data) {
            return current;
        } else if (key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return NULL;
}


struct Node* updateNode(struct Node* root, int oldValue, int newValue) {
    if (searchNode(root, oldValue) == NULL) {
        printf("Value %d not found in the tree.\n", oldValue);
    } else if (searchNode(root, newValue) != NULL && oldValue == newValue) {
        printf("Duplicate value %d not allowed.\n", newValue);
    } else {
        root = deleteNode(root, oldValue);
        root = addNode(root, newValue);
    }
    return root;
}

struct Node* deleteNode(struct Node* root, int key) {
    struct Node* parent = NULL;
    struct Node* current = root;

    while (current != NULL && current->data != key) {
        parent = current;
        if (key < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == NULL) {
        return root;
    }

    if (current->left != NULL && current->right != NULL) {
        struct Node* successorParent = current;
        struct Node* successor = current->right;

        while (successor->left != NULL) {
            successorParent = successor;
            successor = successor->left;
        }

        current->data = successor->data;
        parent = successorParent;
        current = successor;
    }

    struct Node* child;
    if (current->left != NULL) {
        child = current->left;
    } else {
        child = current->right;
    }

    if (parent == NULL) {
        root = child;
    } else if (parent->left == current) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    free(current);
    return root;
}

int main() {
    int choice;
    int value;
    int newValue;

    do {
        printf("\n--- Binary Search Tree ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Enter a number from 1 to 5.\n");
            while (getchar() != '\n') {
            }
            continue;
        }

        if(choice < 1 || choice > 5) {
            printf("Invalid choice. Enter a number from 1 to 5.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    while (getchar() != '\n') {
                    }
                    break;
                }
                root = addNode(root, value);
                break;
            case 2:
                printf("Enter value to search: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    while (getchar() != '\n') {
                    }
                    break;
                }
                if (searchNode(root, value) == NULL) {
                    printf("Value not found.\n");
                } else {
                    printf("Value found.\n");
                }
                break;
            case 3:
                printf("Enter old value and new value: ");
                if (scanf("%d %d", &value, &newValue) != 2) {
                    printf("Invalid values.\n");
                    while (getchar() != '\n') {
                    }
                    break;
                }
                root = updateNode(root, value, newValue);
                break;
            case 4:
                printf("Enter value to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid value.\n");
                    while (getchar() != '\n') {
                    }
                    break;
                }
                if (searchNode(root, value) == NULL) {
                    printf("Value not found.\n");
                } else {
                    root = deleteNode(root, value);
                    printf("Value deleted.\n");
                }
                break;
            case 5:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice. Enter a number from 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}