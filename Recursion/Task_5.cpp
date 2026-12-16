// Task 5: Singly Linked List Operations using Recursion
// Uses the supplied Node.h (Node contains int data and Node* next).
#include <iostream>
#include "Node.h"
using namespace std;

Node* insertBeginning(Node* head, int value) {
    Node* newNode = new Node{value, head};
    return newNode;
}

Node* insertEnd(Node* head, int value) {
    if (head == nullptr)
        return new Node{value, nullptr};

    head->next = insertEnd(head->next, value);
    return head;
}

// Positions are 1-based.
int listLength(Node* head) {
    if (head == nullptr) return 0;
    return 1 + listLength(head->next);
}

Node* insertAtPosition(Node* head, int value, int position) {
    if (position < 1 || position > listLength(head) + 1) {
        cout << "Invalid position.\\n";
        return head;
    }
    if (position == 1)
        return new Node{value, head};
    if (head == nullptr) {
        cout << "Invalid position.\n";
        return nullptr;
    }

    head->next = insertAtPosition(head->next, value, position - 1);
    return head;
}

Node* deleteByValue(Node* head, int value) {
    if (head == nullptr)
        return nullptr;

    if (head->data == value) {
        Node* nextNode = head->next;
        delete head;
        return nextNode;
    }

    head->next = deleteByValue(head->next, value);
    return head;
}

Node* deleteAtPosition(Node* head, int position) {
    if (head == nullptr || position < 1) {
        if (position < 1) cout << "Invalid position.\n";
        else cout << "List is empty or position does not exist.\n";
        return head;
    }

    if (position == 1) {
        Node* nextNode = head->next;
        delete head;
        return nextNode;
    }

    head->next = deleteAtPosition(head->next, position - 1);
    return head;
}

int searchRecursive(Node* head, int value, int position = 1) {
    if (head == nullptr)
        return -1;
    if (head->data == value)
        return position;

    return searchRecursive(head->next, value, position + 1);
}

void displayRecursive(Node* head) {
    if (head == nullptr) {
        cout << "NULL\n";
        return;
    }
    cout << head->data << " -> ";
    displayRecursive(head->next);
}

void clearList(Node* head) {
    if (head == nullptr)
        return;
    clearList(head->next);
    delete head;
}

int main() {
    Node* head = nullptr;
    int choice, value, position;

    do {
        cout << "\n--- TASK 5: RECURSIVE SINGLY LINKED LIST ---\n"
             << "1. Insert at beginning\n2. Insert at end\n"
             << "3. Insert at position\n4. Delete by value\n"
             << "5. Delete at position\n6. Search\n7. Display\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Value: "; cin >> value;
            head = insertBeginning(head, value);
            cout << "List: "; displayRecursive(head);
            break;
        case 2:
            cout << "Value: "; cin >> value;
            head = insertEnd(head, value);
            cout << "List: "; displayRecursive(head);
            break;
        case 3:
            cout << "Value and position: "; cin >> value >> position;
            if (position >= 1) {
                head = insertAtPosition(head, value, position);
                cout << "List: "; displayRecursive(head);
            } else cout << "Invalid position.\n";
            break;
        case 4:
            cout << "Value to delete: "; cin >> value;
            if (searchRecursive(head, value) == -1)
                cout << "Value not found.\n";
            else {
                head = deleteByValue(head, value);
                cout << "List: "; displayRecursive(head);
            }
            break;
        case 5:
            cout << "Position to delete: "; cin >> position;
            if (position < 1 || searchRecursive(head, value) == -2) {
                cout << "Invalid position.\n";
            } else if (head == nullptr) {
                cout << "List is empty.\n";
            } else {
                head = deleteAtPosition(head, position);
                cout << "List: "; displayRecursive(head);
            }
            break;
        case 6: {
            cout << "Value to search: "; cin >> value;
            int foundAt = searchRecursive(head, value);
            if (foundAt == -1) cout << "Not found.\n";
            else cout << "Found at position " << foundAt << ".\n";
            break;
        }
        case 7:
            cout << "List: "; displayRecursive(head);
            break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    clearList(head);
    return 0;
}
