#include <iostream>
#include <stack>
#include <algorithm>  // for std::max
#include <string>     // for reading "Delete X"

// Node structure - same as Task 1
struct Node {
    int data;
    Node* left;
    Node* right;
    Node* parent;
    int height;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        height = 0;
    }
};

class AVL {
private:
    Node* root;

    // Get height safely (-1 for null)
    int getHeight(Node* node) {
        if (node == nullptr) return -1;
        return node->height;
    }

    // Balance factor = left height - right height
    int balanceFactor(Node* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    // Update height of node and all ancestors up to root
    void updateHeight(Node* node) {
        while (node != nullptr) {
            node->height = std::max(getHeight(node->left), getHeight(node->right)) + 1;
            node = node->parent;
        }
    }

    // Right rotation (for LL case)
    Node* rightRotate(Node* y) {                  
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        if (T2) T2->parent = y;
        x->parent = y->parent;
        y->parent = x;

        if (y == root) root = x;
        else if (x->parent->left == y) x->parent->left = x;
        else x->parent->right = x;

        updateHeight(y);
        updateHeight(x);
        return x;
    }


    // Left rotation (for RR case)
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        if (T2) T2->parent = x;
        y->parent = x->parent;
        x->parent = y;

        if (x == root) root = y;
        else if (y->parent->left == x) y->parent->left = y;
        else y->parent->right = y;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Print tree in-order with balance factors
    void printInOrder() {
        if (root == nullptr) return;

        std::stack<Node*> stk;
        Node* curr = root;
        bool first = true;

        while (curr || !stk.empty()) {
            while (curr) {
                stk.push(curr);
                curr = curr->left;
            }
            curr = stk.top(); stk.pop();

            if (!first) std::cout << " ";
            first = false;
            std::cout << curr->data << "(" << balanceFactor(curr) << ")";

            curr = curr->right;
        }
        std::cout << std::endl;
    }

    // Check for imbalance and perform rotation starting from node going up
    void rebalance(Node* node) {
        while (node != nullptr) {
            updateHeight(node);  // Ensure heights are correct first
            int bf = balanceFactor(node);

            // Left heavy
            if (bf > 1) {
                std::cout << "Imbalance at node: " << node->data << std::endl;

                if (balanceFactor(node->left) < 0) {  // LR case
                    std::cout << "LR Case" << std::endl;
                    std::cout << "Left_rotate(" << node->left->data << "), right_rotate(" << node->data << ")" << std::endl;
                    leftRotate(node->left);
                    rightRotate(node);
                } else {  // LL case
                    std::cout << "LL case" << std::endl;
                    std::cout << "right_rotate(" << node->data << ")" << std::endl;
                    rightRotate(node);
                }

                std::cout << "Status: ";
                printInOrder();
                return;  // One rotation fixes the path
            }

            // Right heavy
            if (bf < -1) {
                std::cout << "Imbalance at node: " << node->data << std::endl;

                if (balanceFactor(node->right) > 0) {  // RL case
                    std::cout << "RL Case" << std::endl;
                    std::cout << "right_rotate(" << node->right->data << "), left_rotate(" << node->data << ")" << std::endl;
                    rightRotate(node->right);
                    leftRotate(node);
                } else {  // RR case
                    std::cout << "RR case" << std::endl;
                    std::cout << "Left_rotate(" << node->data << ")" << std::endl;
                    leftRotate(node);
                }

                std::cout << "Status: ";
                printInOrder();
                return;
            }

            node = node->parent;
        }
    }

    // Find node with minimum value (used in deletion)
    Node* findMin(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

public:
    AVL() { root = nullptr; }

    void insert(int key) {
        Node* newNode = new Node(key);

        if (root == nullptr) {
            root = newNode;
            printInOrder();
            std::cout << "Balanced" << std::endl;
            std::cout << "Root=" << root->data << std::endl;
            return;
        }

        // Standard BST insert
        Node* curr = root;
        Node* par = nullptr;
        while (curr) {
            par = curr;
            if (key < curr->data) curr = curr->left;
            else if (key > curr->data) curr = curr->right;
            else {
                delete newNode;
                return;  // duplicate
            }
        }

        newNode->parent = par;
        if (key < par->data) par->left = newNode;
        else par->right = newNode;

        printInOrder();

        // Rebalance starting from the parent of the new node
        rebalance(par);

        // Print final status
        if (std::abs(balanceFactor(root)) <= 1)
            std::cout << "Balanced" << std::endl;
        std::cout << "Root=" << root->data << std::endl;
    }

    void remove(int key) {
        // Find the node to delete
        Node* node = root;
        while (node && node->data != key) {
            if (key < node->data) node = node->left;
            else node = node->right;
        }
        if (!node) return;  // not found

        Node* startRebalance = node->parent;

        // Case 1: No children or one child
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            if (child) child->parent = node->parent;

            if (!node->parent) root = child;
            else if (node->parent->left == node) node->parent->left = child;
            else node->parent->right = child;

            if (!startRebalance && child) startRebalance = child;
        }
        // Case 2: Two children
        else {
            Node* successor = findMin(node->right);
            node->data = successor->data;
            startRebalance = successor->parent;

            if (successor->parent->left == successor)
                successor->parent->left = successor->right;
            else
                successor->parent->right = successor->right;

            if (successor->right) successor->right->parent = successor->parent;
            delete successor;
            successor = nullptr;
        }

        delete node;

        printInOrder();

        if (startRebalance) rebalance(startRebalance);

        if (root && std::abs(balanceFactor(root)) <= 1)
            std::cout << "Balanced" << std::endl;
        if (root)
            std::cout << "Root=" << root->data << std::endl;
    }

    void printTree() {
        printInOrder();
        if (root) std::cout << "Root=" << root->data << std::endl;
    }
};

int main() {
    AVL tree;
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        if (line.find("Delete ") == 0) {
            int key = std::stoi(line.substr(7));
            tree.remove(key);
        } else {
            int key = std::stoi(line);
            if (key == -1) break;
            tree.insert(key);
        }
    }

    return 0;
}
