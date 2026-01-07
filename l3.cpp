#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node* parent;
};

// Create new node
Node* create_node(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;
    return newNode;
}

// Global root
Node* tree_root = NULL;

// Insert into BST
void Insert(int data) {
    Node* newNode = create_node(data);
    Node* temp = tree_root;
    Node* target = NULL;

    if (temp == NULL) {
        tree_root = newNode;
        return;
    }

    while (temp != NULL) {
        target = temp;
        if (data < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }

    newNode->parent = target;
    if (data < target->data)
        target->left = newNode;
    else
        target->right = newNode;
}

// Iterative search
Node* Tree_search(Node* x, int key) {
    while (x != NULL && x->data != key) {
        if (x->data < key)
            x = x->right;
        else
            x = x->left;
    }
    return x;
}

// Print search result
void print_search_result(int key) {
    Node* result = Tree_search(tree_root, key);
    if (result != NULL) {
        cout << "Found " << key << " at address: " << result
             << " (value: " << result->data << ")\n";
    } else {
        cout << "Key " << key << " NOT found (NULL)\n";
    }
}

// Inorder traversal → prints sorted order
void bst_sort(Node* x) {
    if (x == NULL) return;
    bst_sort(x->left);
    cout << x->data << " ";
    bst_sort(x->right);
}

// Helper: find minimum in a subtree
Node* tree_minimum(Node* x) {
    while (x->left != NULL)
        x = x->left;
    return x;
}

// Helper: find maximum in the whole tree
Node* tree_maximum(Node* root) {
    while (root->right != NULL)
        root = root->right;
    return root;
}

// SUCCESSOR FUNCTION
Node* successor(Node* x) {
    // Case 1: x is the maximum node → no successor
    if (x == tree_maximum(tree_root))
        return NULL;

    // Case 2: has right subtree → minimum in right subtree
    if (x->right != NULL)
        return tree_minimum(x->right);

    // Case 3: no right subtree → go up to ancestor
    Node* xp = x->parent;
    while (xp != NULL && x->data > xp->data) {  // while we are coming from right child
        x = xp;
        xp = xp->parent;
    }
    return xp;
}

// Helper to print successor of a node
void print_successor(int key) {
    Node* node = Tree_search(tree_root, key);
    if (node == NULL) {
        cout << "Node " << key << " not in tree!\n";
        return;
    }

    Node* succ = successor(node);
    if (succ != NULL)
        cout << "Successor of " << key << " is " << succ->data << "\n";
    else
        cout << "Successor of " << key << " is NULL (largest node)\n";
}

// Main function
int main() {
    cout << "Inserting: 50, 30, 70, 20, 40, 60, 80\n\n";
    Insert(50);
    Insert(30);
    Insert(70);
    Insert(20);
    Insert(40);
    Insert(60);
    Insert(80);

    cout << "Sorted order (inorder):\n";
    bst_sort(tree_root);
    cout << "\n\n";

    cout << "Searching some keys:\n";
    print_search_result(40);
    print_search_result(55);
    cout << "\n";

    cout << "Successors:\n";
    print_successor(20);  // 30
    print_successor(30);  // 40
    print_successor(40);  // 50
    print_successor(50);  // 60
    print_successor(60);  // 70
    print_successor(70);  // 80
    print_successor(80);  // NULL

    cout << "\nDone!\n";
    return 0;
}