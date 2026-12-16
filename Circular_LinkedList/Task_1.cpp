
// Task 1: Circular Singly Linked List - Insertion and Traversal
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertAtBeginning(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* tail = head;
    while (tail->next != head)
        tail = tail->next;

    newNode->next = head;
    tail->next = newNode;
    head = newNode;
}

void insertAtEnd(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* tail = head;
    while (tail->next != head)
        tail = tail->next;

    tail->next = newNode;
    newNode->next = head;
}

void insertAtPosition(Node*& head, int value, int position) {
    if (position < 1) {
        cout << "Invalid position.\n";
        return;
    }
    if (position == 1) {
        insertAtBeginning(head, value);
        return;
    }
    if (head == nullptr) {
        cout << "Position does not exist.\n";
        return;
    }

    Node* current = head;
    for (int i = 1; i < position - 1 && current->next != head; i++)
        current = current->next;

    if (position > 1 && current->next == head && position != 2) {
        cout << "Position does not exist.\n";
        return;
    }

    Node* newNode = new Node{value, current->next};
    current->next = newNode;
}

void display(Node* head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    Node* current = head;
    do {
        cout << current->data << " ";
        current = current->next;
    } while (current != head);
    cout << '\n';
}

int main() {
    Node* head = nullptr;
    int choice, value, position;

    do {
        cout << "\n--- TASK 1: CIRCULAR LINKED LIST ---\n"
             << "1. Insert at beginning\n2. Insert at end\n"
             << "3. Insert at position\n4. Display\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertAtBeginning(head, value);
            break;
        case 2:
            cout << "Enter value: ";
            cin >> value;
            insertAtEnd(head, value);
            break;
        case 3:
            cout << "Enter value and position (positions start at 1): ";
            cin >> value >> position;
            insertAtPosition(head, value, position);
            break;
        case 4:
            display(head);
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    while (head != nullptr) {
        if (head->next == head) {
            delete head;
            head = nullptr;
        } else {
            Node* tail = head;
            while (tail->next != head) tail = tail->next;
            Node* oldHead = head;
            head = head->next;
            tail->next = head;
            delete oldHead;
        }
    }
    return 0;
}
