#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int height;
    struct Node* left;
    struct Node* right;
};

int getHeight(struct Node* node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

int getMax(int first, int second) {
    if (first > second) {
        return first;
    }
    return second;
}

int getBalance(struct Node* node) {
    if (node == NULL) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

void updateHeight(struct Node* node) {
    if (node != NULL) {
        node->height = 1 + getMax(getHeight(node->left), getHeight(node->right));
    }
}

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* rotateRight(struct Node* root) {
    struct Node* newRoot = root->left;
    struct Node* temp = newRoot->right;

    newRoot->right = root;
    root->left = temp;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

struct Node* rotateLeft(struct Node* root) {
    struct Node* newRoot = root->right;
    struct Node* temp = newRoot->left;

    newRoot->left = root;
    root->right = temp;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

struct Node* balanceTree(struct Node* root) {
    int balance;

    if (root == NULL) {
        return NULL;
    }

    updateHeight(root);
    balance = getBalance(root);

    if (balance > 1) {
        if (getBalance(root->left) < 0) {
            root->left = rotateLeft(root->left);
        }
        return rotateRight(root);
    }

    if (balance < -1) {
        if (getBalance(root->right) > 0) {
            root->right = rotateRight(root->right);
        }
        return rotateLeft(root);
    }

    return root;
}

struct Node* insertNode(struct Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }

    if (data < root->data) {
        root->left = insertNode(root->left, data);
    } else if (data > root->data) {
        root->right = insertNode(root->right, data);
    } else {
        printf("Duplicate values are not allowed.\n");
        return root;
    }

    return balanceTree(root);
}

struct Node* findNode(struct Node* root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }

    if (data < root->data) {
        return findNode(root->left, data);
    }

    return findNode(root->right, data);
}

static int appendPathNode(struct Node*** path, size_t* pathSize,
                          size_t* pathCapacity, struct Node* node) {
    if (*pathSize == *pathCapacity) {
        size_t newCapacity;
        if (*pathCapacity == 0) {
            newCapacity = 8;
        } else {
            newCapacity = *pathCapacity * 2;
        }
        struct Node** newPath = (struct Node**)realloc(
            *path, newCapacity * sizeof(struct Node*));

        if (newPath == NULL) {
            return 0;
        }

        *path = newPath;
        *pathCapacity = newCapacity;
    }

    (*path)[(*pathSize)++] = node;
    return 1;
}

struct Node* deleteNode(struct Node* root, int data) {
    struct Node** path = NULL;
    size_t pathSize = 0;
    size_t pathCapacity = 0;
    struct Node* current = root;

    while (current != NULL) {
        if (!appendPathNode(&path, &pathSize, &pathCapacity, current)) {
            printf("Memory allocation failed\n");
            free(path);
            return root;
        }

        if (data == current->data) {
            break;
        }

        if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == NULL) {
        free(path);
        return root;
    }

    if (current->left != NULL && current->right != NULL) {
        struct Node* successor = current->right;

        while (successor->left != NULL) {
            if (!appendPathNode(&path, &pathSize, &pathCapacity, successor)) {
                printf("Memory allocation failed\n");
                free(path);
                return root;
            }
            successor = successor->left;
        }

        current->data = successor->data;
        current = successor;
    } else {
        --pathSize;
    }

    struct Node* child;
    if (current->left != NULL) {
        child = current->left;
    } else {
        child = current->right;
    }
    if (pathSize == 0) {
        root = child;
    } else {
        struct Node* parent = path[pathSize - 1];
        if (parent->left == current) {
            parent->left = child;
        } else {
            parent->right = child;
        }
    }
    free(current);

    while (pathSize > 0) {
        struct Node* node = path[--pathSize];
        struct Node* balancedSubtree = balanceTree(node);

        if (pathSize == 0) {
            root = balancedSubtree;
        } else {
            struct Node* parent = path[pathSize - 1];
            if (parent->left == node) {
                parent->left = balancedSubtree;
            } else {
                parent->right = balancedSubtree;
            }
        }
    }

    free(path);
    return root;
}

void inorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void freeTree(struct Node* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int readNumber(const char* message) {
    int value;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%d", &value);

        if (result == 1) {
            while (getchar() != '\n') {
            }
            return value;
        }

        printf("Invalid input. Please enter a number.\n");

        while (getchar() != '\n') {
        }
    }
}

void showMenu() {
    printf("\nAVL Tree Operations:\n");
    printf("1. Insert Node\n");
    printf("2. Search Node\n");
    printf("3. Delete Node\n");
    printf("4. Inorder Traversal\n");
    printf("5. Preorder Traversal\n");
    printf("6. Postorder Traversal\n");
    printf("7. Exit\n");
}

int main() {
    struct Node* root = NULL;
    struct Node* found;
    int choice;
    int data;

    do {
        showMenu();
        choice = readNumber("Enter your choice: ");

        if (choice < 1 || choice > 7) {
            printf("Invalid choice. Please enter a number from 1 to 7.\n");
            continue;
        }
        if (choice != 1 && choice != 7 && root == NULL) {
            printf("Tree is empty. Please insert a node first.\n");
            continue;
        }

        switch (choice) {
            case 1:
                data = readNumber("Enter value to insert: ");
                root = insertNode(root, data);
                break;
            case 2:
                data = readNumber("Enter value to search: ");
                found = findNode(root, data);
                if (found != NULL) {
                    printf("%d was found.\n", data);
                } else {
                    printf("%d was not found.\n", data);
                }
                break;
            case 3:
                data = readNumber("Enter value to delete: ");
                if (findNode(root, data) == NULL) {
                    printf("%d was not found.\n", data);
                } else {
                    root = deleteNode(root, data);
                    printf("%d was deleted.\n", data);
                }
                break;
            case 4:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                printf("Preorder Traversal: ");
                preorder(root);
                printf("\n");
                break;
            case 6:
                printf("Postorder Traversal: ");
                postorder(root);
                printf("\n");
                break;
            case 7:
                freeTree(root);
                printf("Exiting...\n");
                break;
        }
    } while (choice != 7);

    return 0;
}
