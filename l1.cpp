#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = nullptr;
Node* tail = nullptr;

void insert_front(int key) {
    Node* newNode = new Node{key, nullptr};
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        newNode->next = head;
        head = newNode;
    }
}

void insert_back(int key) {
    Node* newNode = new Node{key, nullptr};
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void insert_after_node(int key, int v) {
    Node* temp = head;
    while (temp != nullptr && temp->data != v)
        temp = temp->next;
    if (temp == nullptr) {
        cout << "Value not found\n";
        return;
    }
    Node* newNode = new Node{key, temp->next};
    temp->next = newNode;
    if (temp == tail)
        tail = newNode;
}

void update_node(int key, int v) {
    Node* temp = head;
    while (temp != nullptr && temp->data != v)
        temp = temp->next;
    if (temp == nullptr) {
        cout << "Value not found\n";
        return;
    }
    temp->data = key;
}

void remove_head() {
    if (head == nullptr) {
        cout << "Underflow\n";
        return;
    }
    Node* temp = head;
    head = head->next;
    delete temp;
    if (head == nullptr)
        tail = nullptr;
}

void remove_element(int key) {
    if (head == nullptr) {
        cout << "Underflow\n";
        return;
    }
    if (head->data == key) {
        remove_head();
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr && temp->next->data != key)
        temp = temp->next;
    if (temp->next == nullptr) {
        cout << "Value not found\n";
        return;
    }
    Node* delNode = temp->next;
    temp->next = delNode->next;
    if (delNode == tail)
        tail = temp;
    delete delNode;
}

void remove_end() {
    if (head == nullptr) {
        cout << "Underflow\n";
        return;
    }
    if (head == tail) {
        remove_head();
        return;
    }
    Node* temp = head;
    while (temp->next != tail)
        temp = temp->next;
    delete tail;
    tail = temp;
    tail->next = nullptr;
}

void print_list() {
    if (head == nullptr) {
        cout << "Head=Null, Tail=Null, Empty\n";
        return;
    }
    cout << "Head=" << head->data << ", Tail=" << tail->data << ", ";
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data;
        if (temp->next != nullptr) cout << " ";
        temp = temp->next;
    }
    cout << "\n";
}

int main() {
    int choice, key, v;
    while (true) {
        cin >> choice;
        if (choice == 8) break;
        switch(choice) {
            case 1:
                cin >> key;
                insert_front(key);
                print_list();
                break;
            case 2:
                cin >> key;
                insert_back(key);
                print_list();
                break;
            case 3:
                cin >> key >> v;
                insert_after_node(key, v);
                print_list();
                break;
            case 4:
                cin >> key >> v;
                update_node(key, v);
                print_list();
                break;
            case 5:
                remove_head();
                print_list();
                break;
            case 6:
                cin >> key;
                remove_element(key);
                print_list();
                break;
            case 7:
                remove_end();
                print_list();
                break;
            default:
                cout << "Invalid choice\n";
        }
    }
    return 0;
}
