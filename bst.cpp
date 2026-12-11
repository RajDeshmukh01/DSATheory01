
#include <iostream>
using namespace std;

// Node of the tree
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// C = Create / Insert
// Inserts a new node into the BST
Node* insert(Node* root, int value) {
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }

    // If value already exists, we ignore duplicate insertions
    return root;
}

// R = Read / Search
// Searches for a value in the BST
Node* search(Node* root, int key) {
    if (root == nullptr || root->data == key) {
        return root;
    }

    if (key < root->data) {
        return search(root->left, key);
    }

    return search(root->right, key);
}

// U = Update
// Finds the node with oldValue and changes it to newValue
Node* update(Node* root, int oldValue, int newValue) {
    if (root == nullptr) {
        return nullptr;
    }

    if (oldValue == root->data) {
        root->data = newValue;
        return root;
    }

    if (oldValue < root->data) {
        return update(root->left, oldValue, newValue);
    }

    return update(root->right, oldValue, newValue);
}

// Helper function to find the minimum node in a subtree
Node* minValueNode(Node* node) {
    Node* current = node;

    while (current && current->left != nullptr) {
        current = current->left;
    }

    return current;
}

// D = Delete
// Deletes a node containing the value key
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) {
        return root;
    }

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // Case 1: No left child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Case 2: No right child
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children
        // Replace current node with inorder successor
        Node* temp = minValueNode(root->right);

        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Traversal: Inorder -> Left, Root, Right
// This prints the BST in sorted order
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->