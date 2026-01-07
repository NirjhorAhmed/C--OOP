#include <iostream>
#include <cstring>  // For strlen, if using char arrays

struct node {
    bool endmark;
    node* next[26];
    node() {
        endmark = false;
        for (int i = 0; i < 26; i++) {
            next[i] = nullptr;  // Use nullptr in modern C++
        }
    }
};

node* root;

void insert(const std::string& str) {
    node* curr = root;
    for (char ch : str) {
        int idx = ch - 'a';
        if (curr->next[idx] == nullptr) {
            curr->next[idx] = new node();
        }
        curr = curr->next[idx];
    }
    curr->endmark = true;
}

bool search(const std::string& str) {
    node* curr = root;
    for (char ch : str) {
        int idx = ch - 'a';
        if (curr->next[idx] == nullptr) {
            return false;
        }
        curr = curr->next[idx];
    }
    return curr->endmark;
}

int main() {
    root = new node();
    
    // Example insertions
    insert("algo");
    insert("also");
    insert("tom");
    insert("tommy");
    insert("to");
    
    // Searches
    std::cout << std::boolalpha;  // Print true/false
    std::cout << "Search 'algo': " << search("algo") << std::endl;  // true
    std::cout << "Search 'tom': " << search("tom") << std::endl;    // true
    std::cout << "Search 'tomm': " << search("tomm") << std::endl;  // false (prefix of 'tommy' but not a word)
    
    // Clean up memory (optional, but good practice; implement delete function for full cleanup)
    return 0;
}