#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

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
    struct Node* newNode = createNode(value);
    if (newNode == NULL) {
        return root;
    }

    if (root == NULL) {
        printf("%d added as root.\n", value);
        return newNode;
    }

    struct Node* current = root;
    while (1) {
        char direction;
        printf("At node %d: add to (l)eft or (r)ight? ", current->data);
        scanf(" %c", &direction);

        if (direction == 'l' || direction == 'L') {
            if (current->left == NULL) {
                current->left = newNode;
                printf("%d added to the left of %d.\n", value, current->data);
                return root;
            }
            current = current->left;
        } else {
            if (current->right == NULL) {
                current->right = newNode;
                printf("%d added to the right of %d.\n", value, current->data);
                return root;
            }
            current = current->right;
        }
    }
}

int deleteNode(struct Node** root, int value) {
    if (*root == NULL) {
        return 0;
    }

    struct Node* node = *root;
    if (node->data == value) {
        if (node->left == NULL) {
            *root = node->right;
        } else if (node->right == NULL) {
            *root = node->left;
        } else {
            struct Node* rightmost = node->left;
            while (rightmost->right != NULL) {
                rightmost = rightmost->right;
            }
            rightmost->right = node->right;
            *root = node->left;
        }
        free(node);
        return 1;
    }

    if (deleteNode(&node->left, value)) {
        return 1;
    }
    return deleteNode(&node->right, value);
}

void preorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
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

int main(void) {
    struct Node* root = NULL;
    int choice, value;

    do {
        printf("\n--- Binary Tree Menu ---\n");
        printf("1. Add node\n");
        printf("2. Preorder traversal\n");
        printf("3. Inorder traversal\n");
        printf("4. Postorder traversal\n");
        printf("5. Delete node\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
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
                printf("Enter value to delete: ");
                scanf("%d", &value);
                if (deleteNode(&root, value)) {
                    printf("%d deleted.\n", value);
                } else {
                    printf("%d was not found.\n", value);
                }
                break;
            case 6:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);

    freeTree(root);
    printf("Goodbye!\n");
    return 0;
}