
#include <iostream>
#include "Node.h"
using namespace std;

void displayRecursive(Node* head) {
    if (head == nullptr)             // Base case
        return;

    cout << head->data << " -> ";
    displayRecursive(head->next);    // Recursive call
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;
    int n, value;

    cout << "How many nodes? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter value: ";
        cin >> value;

        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;

        if (head == nullptr)
            head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    cout << "List: ";
    displayRecursive(head);
    cout << "NULL\n";

    // Delete nodes (cleanup)
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}
