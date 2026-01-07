#include <iostream>
using namespace std;

// Node structure with parent pointer (as in PDF)
struct Node {
    int data;
    Node* left;
    Node* right;
    Node* parent;  // Key difference: parent pointer for transplant
};

// Function to create a new node
Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = newNode->right = newNode->parent = nullptr;
    return newNode;
}

// Insert function (recursive, updates parents)
Node* insert(Node* root, int data) {
    if (root == nullptr) {
        return createNode(data);
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
        root->left->parent = root;  // Set parent
    } else if (data > root->data) {
        root->right = insert(root->right, data);
        root->right->parent = root;  // Set parent
    }
    return root;
}

// Inorder print (left-root-right, shows sorted order)
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// The transplant function (translated from PDF pseudocode)
void transplant(Node*& root, Node* u, Node* v) {
    // Beginner note: '&' means we can change the root if needed
    if (u->parent == nullptr) {  // u is root
        root = v;  // Make v the new root
    } else if (u == u->parent->left) {  // u is left child
        u->parent->left = v;  // Parent's left now points to v
    } else {  // u is right child
        u->parent->right = v;  // Parent's right now points to v
    }
    if (v != nullptr) {  // If v exists, update its parent
        v->parent = u->parent;
    }
    // Note: We don't delete u here; caller does that if needed
}

// Example usage (simple deletion using transplant for a leaf)
int main() {
    Node* root = nullptr;
    // Build a sample tree: 50, 30, 70, 105 (leaf)
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 105);  // Leaf under 70

    cout << "Before transplant (inorder): ";
    inorder(root);
    cout << endl;  // Output: 30 50 70 105

    // Find node to "delete" (105, a leaf)
    Node* z = root->right->right;  // 105
    // Use transplant to replace z with NULL (remove leaf)
    transplant(root, z, nullptr);
    delete z;  // Free memory

    cout << "After transplant (inorder): ";
    inorder(root);
    cout << endl;  // Output: 30 50 70

    return 0;
}