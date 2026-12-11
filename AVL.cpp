// AVL Tree implementation in C++
// AVL Tree is a self-balancing Binary Search Tree.
// It maintains a balance factor so the tree stays balanced after insertions/deletions.
// Balance factor = height(left subtree) - height(right subtree)
// For AVL, balance factor must always be in {-1, 0, 1}.

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int value) : key(value), left(nullptr), right(nullptr), height(1) {}
};

// Returns height of a node.
// If node is null, height is 0.
int getHeight(Node* node) {
    if (node == nullptr) return 0;
    return node->height;
}

// Returns balance factor of a node.
// Positive means left-heavy, negative means right-heavy.
int getBalanceFactor(Node* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Updates the height of a node after child changes.
void updateHeight(Node* node) {
    if (node == nullptr) return;
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

// Left rotation
// Used when tree becomes right-heavy.
Node* rotateLeft(Node* root) {
    Node* newRoot = root->right;
    root->right = newRoot->left;
    newRoot->left = root;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// Right rotation
// Used when tree becomes left-heavy.
Node* rotateRight(Node* root) {
    Node* newRoot = root->left;
    root->left = newRoot->right;
    newRoot->right = root;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// Left-Right rotation
// Used when left subtree is right-heavy.
Node* rotateLeftRight(Node* root) {
    root->left = rotateLeft(root->left);
    return rotateRight(root);
}

// Right-Left rotation
// Used when right subtree is left-heavy.
Node* rotateRightLeft(Node* root) {
    root->right = rotateRight(root->right);
    return rotateLeft(root);
}

// Rebalances the tree after insertion/deletion.
Node* rebalance(Node* root) {
    if (root == nullptr) return nullptr;

    int balance = getBalanceFactor(root);

    // Left heavy
    if (balance > 1) {
        if (getBalanceFactor(root->left) < 0) {
            return rotateLeftRight(root);
        }
        return rotateRight(root);
    }

    // Right heavy
    if (balance < -1) {
        if (getBalanceFactor(root->right) > 0) {
            return rotateRightLeft(root);
        }
        return rotateLeft(root);
    }

    return root;
}

// C = Create / Insert
// Inserts a value into the AVL tree.
Node* insert(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        // Duplicate keys are not inserted.
        return root;
    }

    updateHeight(root);
    return rebalance(root);
}

// R = Read / Search
// Searches for a key in the AVL tree.
Node* search(Node* root, int key) {
    if (root == nullptr || root->key == key) {
        return root;
    }

    if (key < root->key) {
        return search(root->left, key);
    }

    return search(root->right, key);
}

// Returns the node with the smallest key in a subtree.
Node* minValueNode(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// D = Delete
// Deletes a key from the AVL tree.
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) {
        return root;
    }

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        // Node with only one child or no child
        if (root->left == nullptr || root->right == nullptr) {
            Node* temp = root->left ? root->left : root->right;

            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else {
                *root = *temp; // copy child data
                delete temp;
            }
        } else {
            // Node with two children:
            // Replace with inorder successor (smallest in right subtree)
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }

    if (root == nullptr) return root;

    updateHeight(root);
    return rebalance(root);
}

// Traversal: Inorder -> Left, Root, Right
// For BST, inorder gives sorted order.
void inorder(Node* root) {
    if (root == nullptr) return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

// Traversal: Preorder -> Root, Left, Right
void preorder(Node* root) {
    if (root == nullptr) return;

    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

// Traversal: Postorder -> Left, Right, Root
void postorder(Node* root) {
    if (root == nullptr) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

int main() {
    Node* root = nullptr;

    // Insert values
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 25);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 35);

    cout << "Inorder traversal: ";
    inorder(root);
    cout << "\n";

    cout << "Preorder traversal: ";
    preorder(root);
    cout << "\n";

    cout << "Postorder traversal: ";
    postorder(root);
    cout << "\n";

    // Search
    int key = 25;
    Node* found = search(root, key);
    if (found != nullptr) {
        cout << "Found " << key << " in the AVL tree.\n";
    } else {
        cout << key << " not found.\n";
    }

    // Delete
    root = deleteNode(root, 20);

    cout << "After deleting 20, inorder traversal: ";
    inorder(root);
    cout << "\n";

    return 0;
}