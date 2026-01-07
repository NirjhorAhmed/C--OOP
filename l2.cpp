#include <iostream>
using namespace std;

/*
    =========================
    NODE DEFINITION
    =========================
    Each node of a doubly linked list contains:
    1) data  -> the value stored in the node
    2) prev  -> pointer to the previous node
    3) next  -> pointer to the next node
*/
struct Node {
    int data;       // stores the actual value
    Node* prev;     // pointer to the previous node
    Node* next;     // pointer to the next node
};

/*
    =========================
    GLOBAL HEAD POINTER
    =========================
    head always points to the first node of the list.
    If head == NULL, the list is empty.
*/
Node* head = NULL;

/*
    =========================
    CREATE A NEW NODE
    =========================
    This function:
    - allocates memory for a new node
    - assigns the given value
    - initializes prev and next to NULL
    - returns the address of the new node
*/
Node* createNode(int value) {
    Node* newNode = new Node;   // allocate memory dynamically

    newNode->data = value;      // store the value inside the node
    newNode->prev = NULL;       // no previous node yet
    newNode->next = NULL;       // no next node yet

    return newNode;             // return address of the node
}

/*
    =========================
    INSERT AT FRONT
    =========================
    Inserts a new node at the beginning of the list
*/
void insertFront(int value) {

    Node* newNode = createNode(value);  // create a new node

    // Case 1: If the list is empty
    if (head == NULL) {
        head = newNode;  // new node becomes the first node
        return;
    }

    // Case 2: List is not empty

    newNode->next = head;   // new node points forward to old head
    head->prev = newNode;   // old head points back to new node
    head = newNode;         // update head to new node
}

/*
    =========================
    INSERT AT END
    =========================
    Inserts a new node at the end of the list
*/
void insertEnd(int value) {

    Node* newNode = createNode(value);  // create a new node

    // Case 1: Empty list
    if (head == NULL) {
        head = newNode;  // new node becomes the head
        return;
    }

    // Case 2: List is not empty
    Node* temp = head;

    // Traverse until the last node
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // temp is now the last node
    temp->next = newNode;      // last node points to new node
    newNode->prev = temp;      // new node points back to last node
}

/*
    =========================
    INSERT AFTER A VALUE
    =========================
    Inserts a new node AFTER the node containing target value
*/
void insertAfter(int target, int value) {

    Node* temp = head;

    // Search for the target value
    while (temp != NULL && temp->data != target) {
        temp = temp->next;
    }

    // If target value not found
    if (temp == NULL) {
        cout << "Value not found\n";
        return;
    }

    Node* newNode = createNode(value);

    // Step 1: connect new node to the next node
    newNode->next = temp->next;

    // Step 2: if temp is not the last node
    if (temp->next != NULL) {
        temp->next->prev = newNode;
    }

    // Step 3: connect temp to new node
    temp->next = newNode;
    newNode->prev = temp;
}

/*
    =========================
    DELETE A VALUE
    =========================
    Deletes the first node that contains the given value
*/
void deleteValue(int value) {

    Node* temp = head;

    // Search for the node to delete
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }

    // If value not found
    if (temp == NULL) {
        cout << "Value not found\n";
        return;
    }

    // Case 1: Deleting the head node
    if (temp == head) {
        head = temp->next;          // move head forward

        if (head != NULL) {
            head->prev = NULL;      // new head has no previous node
        }
    }
    // Case 2: Deleting a middle or last node
    else {
        temp->prev->next = temp->next;

        if (temp->next != NULL) {
            temp->next->prev = temp->prev;
        }
    }

    delete temp;  // free memory
}

/*
    =========================
    DISPLAY FORWARD
    =========================
    Prints the list from head to last node
*/
void displayForward() {

    Node* temp = head;

    cout << "Forward: ";

    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;  // move to next node
    }

    cout << endl;
}

/*
    =========================
    DISPLAY BACKWARD
    =========================
    Prints the list from last node to head
*/
void displayBackward() {

    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    Node* temp = head;

    // Go to the last node
    while (temp->next != NULL) {
        temp = temp->next;
    }

    cout << "Backward: ";

    // Traverse backward
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->prev;
    }

    cout << endl;
}

/*
    =========================
    MAIN FUNCTION
    =========================
    Demonstrates all operations
*/
int main() {

    insertFront(30);   // List: 30
    insertFront(20);   // List: 20 30
    insertFront(10);   // List: 10 20 30

    insertEnd(40);     // List: 10 20 30 40
    insertEnd(50);     // List: 10 20 30 40 50

    displayForward();
    displayBackward();

    insertAfter(30, 35);  // Insert 35 after 30
    displayForward();

    deleteValue(20);      // Delete 20
    displayForward();

    deleteValue(50);      // Delete last element
    displayForward();

    return 0;
}
