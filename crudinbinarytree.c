#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct QueueNode {
    struct Node* treeNode;
    struct QueueNode* next;
};

struct Queue {
    struct QueueNode* front;
    struct QueueNode* rear;
};

int readInt(const char* message) {
    int value;
    char ch;

    while (1) {
        printf("%s", message);
        if (scanf("%d", &value) == 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            return value;
        }

        printf("Invalid input. Please enter a valid integer.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void enqueue(struct Queue* q, struct Node* node) {
    struct QueueNode* newNode = (struct QueueNode*)malloc(sizeof(struct QueueNode));
    if (newNode == NULL) {
        printf("Queue memory allocation failed.\n");
        exit(1);
    }

    newNode->treeNode = node;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = newNode;
        q->rear = newNode;
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;
}

struct Node* dequeue(struct Queue* q) {
    if (q->front == NULL) {
        return NULL;
    }

    struct QueueNode* temp = q->front;
    struct Node* node = temp->treeNode;

    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return node;
}

int isQueueEmpty(struct Queue* q) {
    return q->front == NULL;
}

struct Node* insertNode(struct Node* root, int value) {
    struct Node* newNode = createNode(value);

    if (root == NULL) {
        return newNode;
    }

    struct Queue q = {NULL, NULL};
    enqueue(&q, root);

    while (!isQueueEmpty(&q)) {
        struct Node* current = dequeue(&q);

        if (current->left == NULL) {
            current->left = newNode;
            return root;
        } else {
            enqueue(&q, current->left);
        }

        if (current->right == NULL) {
            current->right = newNode;
            return root;
        } else {
            enqueue(&q, current->right);
        }
    }

    return root;
}

void printPreorder(struct Node* root) {
    if (root == NULL) {
        return;
    }

    printf("%d ", root->data);
    printPreorder(root->left);
    printPreorder(root->right);
}

void printInorder(struct Node* root) {
    if (root == NULL) {
        return;
    }

    printInorder(root->left);
    printf("%d ", root->data);
    printInorder(root->right);
}

void printPostorder(struct Node* root) {
    if (root == NULL) {
        return;
    }

    printPostorder(root->left);
    printPostorder(root->right);
    printf("%d ", root->data);
}

void displayTree(struct Node* root) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    printf("\nPreorder: ");
    printPreorder(root);
    printf("\n");

    printf("Inorder: ");
    printInorder(root);
    printf("\n");

    printf("Postorder: ");
    printPostorder(root);
    printf("\n");
}

struct Node* findNode(struct Node* root, int target, struct Node** parent, int* isLeftChild) {
    struct Node* current = root;
    *parent = NULL;
    *isLeftChild = 0;

    while (current != NULL) {
        if (current->data == target) {
            return current;
        }

        *parent = current;

        if (target < current->data) {
            *isLeftChild = 1;
            current = current->left;
        } else {
            *isLeftChild = 0;
            current = current->right;
        }
    }

    return NULL;
}

struct Node* updateNode(struct Node* root, int oldValue, int newValue) {
    struct Node* temp = root;

    if (root == NULL) {
        printf("Tree is empty.\n");
        return root;
    }

    while (temp != NULL) {
        if (temp->data == oldValue) {
            temp->data = newValue;
            printf("Value updated successfully.\n");
            return root;
        }

        if (oldValue < temp->data) {
            temp = temp->left;
        } else {
            temp = temp->right;
        }
    }

    printf("Value not found.\n");
    return root;
}

struct Node* deleteNode(struct Node* root, int key) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return NULL;
    }

    struct Node* parent = NULL;
    struct Node* current = root;
    int isLeft = 0;

    while (current != NULL && current->data != key) {
        parent = current;

        if (key < current->data) {
            isLeft = 1;
            current = current->left;
        } else {
            isLeft = 0;
            current = current->right;
        }
    }

    if (current == NULL) {
        printf("Value not found.\n");
        return root;
    }

    if (current->left == NULL && current->right == NULL) {
        if (parent == NULL) {
            free(current);
            return NULL;
        }
        if (isLeft) {
            parent->left = NULL;
        } else {
            parent->right = NULL;
        }
        free(current);
        return root;
    }

    if (current->left == NULL || current->right == NULL) {
        struct Node* child = (current->left != NULL) ? current->left : current->right;

        if (parent == NULL) {
            free(current);
            return child;
        }

        if (isLeft) {
            parent->left = child;
        } else {
            parent->right = child;
        }

        free(current);
        return root;
    }

    struct Node* successorParent = current;
    struct Node* successor = current->right;

    while (successor->left != NULL) {
        successorParent = successor;
        successor = successor->left;
    }

    current->data = successor->data;

    if (successorParent->left == successor) {
        successorParent->left = successor->right;
    } else {
        successorParent->right = successor->right;
    }

    free(successor);
    printf("Value deleted successfully.\n");
    return root;
}

void printMenu() {
    printf("\n===== Binary Tree Menu =====\n");
    printf("1. Insert Node\n");
    printf("2. Display Tree\n");
    printf("3. Update Node\n");
    printf("4. Delete Node\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    struct Node* root = NULL;
    int choice;
    int value;
    int oldValue;
    int newValue;

    while (1) {
        printMenu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n') {
            }
            continue;
        }

        while (getchar() != '\n') {
        }

        if (choice < 1 || choice > 5) {
            printf("Invalid choice. Please select from 1 to 5.\n");
            continue;
        }

        switch (choice) {
            case 1:
                value = readInt("Enter value to insert: ");
                root = insertNode(root, value);
                printf("Node inserted successfully.\n");
                break;

            case 2:
                displayTree(root);
                break;

            case 3:
                if (root == NULL) {
                    printf("Tree is empty. Nothing to update.\n");
                    break;
                }

                oldValue = readInt("Enter value to update: ");
                newValue = readInt("Enter new value: ");
                root = updateNode(root, oldValue, newValue);
                break;

            case 4:
                if (root == NULL) {
                    printf("Tree is empty. Nothing to delete.\n");
                    break;
                }

                value = readInt("Enter value to delete: ");
                root = deleteNode(root, value);
                break;

            case 5:
                printf("Exiting program.\n");
                return 0;
        }
    }

    return 0;
}