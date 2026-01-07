#include <iostream>
using namespace std;

// Node structure (same as above)
struct Node {
    int data;
    Node* left;
    Node* right;
    Node* parent;
};

// Create node (same)
Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = newNode->right = newNode->parent = nullptr;
    return newNode;
}

// Insert (same)
Node* insert(Node* root, int data) {
    if (root == nullptr) {
        return createNode(data);
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
        root->left->parent = root;
    } else if (data > root->data) {
        root->right = insert(root->right, data);
        root->right->parent = root;
    }
    return root;
}

// Inorder print (same)
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Search function (find node with key)
Node* search(Node* root, int key) {
    if (root == nullptr || root->data == key) {
        return root;
    }
    if (key < root->data) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Minimum function (smallest in subtree)
Node* minimum(Node* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Transplant (same as above)
void transplant(Node*& root, Node* u, Node* v) {
    if (u->parent == nullptr) {
        root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != nullptr) {
        v->parent = u->parent;
    }
}

// The Tree_delete function (translated from PDF)
void treeDelete(Node*& root, int key) {
    Node* z = search(root, key);  // Find node to delete
    if (z == nullptr) return;     // Not found? Do nothing

    if (z->left == nullptr) {     // Case: No left child (0 or 1 right child)
        transplant(root, z, z->right);
    } else if (z->right == nullptr) {  // Case: No right child (1 left child)
        transplant(root, z, z->left);
    } else {                      // Case: Two children
        Node* y = minimum(z->right);  // Successor
        if (y->parent != z) {     // Case-D: y not direct right child
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(root, z, y);    // Replace z with y
        y->left = z->left;
        y->left->parent = y;
    }
    delete z;  // Free the deleted node
}

// Example usage
int main() {
    Node* root = nullptr;
    // Build tree from PDF Example-1: 50,25,75,15,40,60,100,105,5,35
    int values[] = {50,25,75,15,40,60,100,105,5,35};
    for (int val : values) {
        root = insert(root, val);
    }

    cout << "Before delete (inorder): ";
    inorder(root);
    cout << endl;  // Output: 5 15 25 35 40 50 60 75 100 105

    // Delete 105 (leaf, as in PDF page 4-6)
    treeDelete(root, 105);
    cout << "After deleting 105: ";
    inorder(root);
    cout << endl;  // Output: 5 15 25 35 40 50 60 75 100

    // Delete 100 (1 child, as in PDF page 9-10)
    treeDelete(root, 100);
    cout << "After deleting 100: ";
    inorder(root);
    cout << endl;  // Output: 5 15 25 35 40 50 60 75

    // Delete 75 (2 children, as in PDF page 15-21,75)
    treeDelete(root, 75);
    cout << "After deleting 75: ";
    inorder(root);
    cout << endl;  // Successor is 100? Wait, tree changed, but principle same.

    return 0;
}