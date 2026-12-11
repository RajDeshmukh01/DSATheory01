/*
 * AVL Tree in C
 * Compile: gcc -Wall -o avl avl.c
 * Run:     ./avl
 *
 * Height convention: NULL = 0, leaf = 1
 * Balance factor (BF) = height(left) - height(right), must stay in {-1, 0, +1}
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    int height; /* Cached height keeps balance checks efficient. */
} Node;

/* ---------- helpers ---------- */

static int max_int(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

int height(Node *n) {
    if (n) {
        return n->height;
    } else {
        return 0;
    }
}

void update(Node *n) {
    n->height = 1 + max_int(height(n->left), height(n->right));
}

int balance(Node *n) {
    if (n) {
        return height(n->left) - height(n->right);
    } else {
        return 0;
    }
}

Node *new_node(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1; /* a new node is a leaf */
    return n;
}

/* ---------- rotations (each returns the NEW subtree root) ---------- */

/* Fixes LL: z's left child y moves up, z becomes y's right child */
Node *rotate_right(Node *z) {
    Node *y = z->left;
    Node *t3 = y->right;

    y->right = z;  /* y goes up, z comes down on the right */
    z->left = t3;  /* z adopts y's old right child */

    update(z);     /* z is lower now, so update it FIRST */
    update(y);
    return y;
}

/* Fixes RR: mirror image of rotate_right */
Node *rotate_left(Node *z) {
    Node *y = z->right;
    Node *t2 = y->left;

    y->left = z;
    z->right = t2;

    update(z);
    update(y);
    return y;
}

/* ---------- the heart of AVL: detect the case, apply the fix ---------- */

Node *rebalance(Node *node) {
    update(node);
    int bf = balance(node);

    if (bf > 1) {                          /* left heavy */
        if (balance(node->left) < 0)       /* LR: rotate the child first. */
            node->left = rotate_left(node->left);
        return rotate_right(node);         /* Fix LL, or finish LR. */
    }

    if (bf < -1) {                         /* right heavy */
        if (balance(node->right) > 0)      /* RL: rotate the child first. */
            node->right = rotate_right(node->right);
        return rotate_left(node);          /* Fix RR, or finish RL. */
    }

    return node;                           /* No rotation is needed. */
}

/* ---------- insert / delete ---------- */

Node *insert(Node *node, int key) {
    if (!node) return new_node(key);

    /* Insert as in a BST, then rebalance each ancestor on the way back up. */
    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;                       /* no duplicates */

    return rebalance(node);                /* fix on the way back up */
}

Node *min_node(Node *n) {
    /* The leftmost node has the smallest key in this subtree. */
    while (n->left) n = n->left;
    return n;
}

Node *delete_node(Node *node, int key) {
    if (!node) return NULL;

    if (key < node->key) {
        node->left = delete_node(node->left, key);
    } else if (key > node->key) {
        node->right = delete_node(node->right, key);
    } else {
        /* found it: 0 or 1 child */
        if (!node->left || !node->right) {
            Node *child;
            if (node->left) {
                child = node->left;
            } else {
                child = node->right;
            }
            free(node);
            return child;                  /* may be NULL */
        }
        /* For 2 children, replace the key with its successor, then remove it. */
        Node *succ = min_node(node->right);
        node->key = succ->key;
        node->right = delete_node(node->right, succ->key);
    }
    return rebalance(node);
}

/* ---------- search / printing / cleanup ---------- */

int search(Node *node, int key) {
    /* BST ordering lets each comparison discard one subtree. */
    while (node) {
        if (key == node->key) {
            return 1;
        }
        if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return 0;
}

void inorder(Node *n) {
    if (!n) return;
    /* Left, node, right visits keys in sorted order. */
    inorder(n->left);
    printf("%d ", n->key);
    inorder(n->right);
}

/* Prints the tree sideways: right subtree on top, root at the left edge */
void print_tree(Node *n, int depth) {
    if (!n) return;
    print_tree(n->right, depth + 1);
    for (int i = 0; i < depth; i++) printf("    ");
    printf("%d (h=%d, bf=%d)\n", n->key, n->height, balance(n));
    print_tree(n->left, depth + 1);
}

void free_tree(Node *n) {
    if (!n) return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

/* ---------- demo ---------- */

static void demo_case(const char *name, int a, int b, int c) {
    Node *root = NULL;
    /* Three ordered inserts trigger the named rotation pattern. */
    root = insert(root, a);
    root = insert(root, b);
    root = insert(root, c);
    printf("=== %s: insert %d, %d, %d ===\n", name, a, b, c);
    print_tree(root, 0);
    printf("\n");
    free_tree(root);
}

int main(void) {
    /* The four rotation cases, each ends with 20 as the root */
    demo_case("LL (right rotate)",            30, 20, 10);
    demo_case("RR (left rotate)",             10, 20, 30);
    demo_case("LR (left then right rotate)",  30, 10, 20);
    demo_case("RL (right then left rotate)",  10, 30, 20);

    /* Sorted input would turn a plain BST into a stick */
    Node *root = NULL;
    int keys[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(keys) / sizeof(keys[0]);
    for (int i = 0; i < n; i++) root = insert(root, keys[i]);

    printf("=== Inserted 10 20 30 40 50 25 ===\n");
    print_tree(root, 0);
    printf("Inorder: ");
    inorder(root);
    printf("\nRoot = %d, height = %d\n\n", root->key, root->height);

    printf("search(25) = %d, search(99) = %d\n\n", search(root, 25), search(root, 99));

    root = delete_node(root, 10);
    root = delete_node(root, 20);
    printf("=== After deleting 10 and 20 ===\n");
    print_tree(root, 0);
    printf("Inorder: ");
    inorder(root);
    printf("\n");

    free_tree(root);
    return 0;
}