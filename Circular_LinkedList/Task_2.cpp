
// Task 2: Circular Singly Linked List - Delete, Search, Update and Count
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertAtEnd(Node*& head, int value) {
    Node* newNode = new Node{value, nullptr};
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }
    Node* tail = head;
    while (tail->next != head) tail = tail->next;
    tail->next = newNode;
    newNode->next = head;
}

void deleteFromBeginning(Node*& head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }
    if (head->next == head) {
        delete head;
        head = nullptr;
        return;
    }
    Node* tail = head;
    while (tail->next != head) tail = tail->next;
    Node* oldHead = head;
    head = head->next;
    tail->next = head;
    delete oldHead;
    cout << "First node deleted.\n";
}

void deleteFromEnd(Node*& head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }
    if (head->next == head) {
        delete head;
        head = nullptr;
        cout << "Last node deleted.\n";
        return;
    }
    Node* current = head;
    while (current->next->next != head)
        current = current->next;

    delete current->next;
    current->next = head;
    cout << "Last node deleted.\n";
}

void deleteFromPosition(Node*& head, int position) {
    if (position < 1 || head == nullptr) {
        cout << "Invalid position or empty list.\n";
        return;
    }
    if (position == 1) {
        deleteFromBeginning(head);
        return;
    }

    Node* current = head;
    for (int i = 1; i < position - 1 && current->next != head; i++)
        current = current->next;

    if (current->next == head) {
        cout << "Position does not exist.\n";
        return;
    }

    Node* nodeToDelete = current->next;
    current->next = nodeToDelete->next;
    delete nodeToDelete;
    cout << "Node deleted.\n";
}

void search(Node* head, int value) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }
    Node* current = head;
    int position = 1;
    do {
        if (current->data == value) {
            cout << "Value found at position " << position << ".\n";
            return;
        }
        current = current->next;
        position++;
    } while (current != head);
    cout << "Value not found.\n";
}

void update(Node* head, int position, int newValue) {
    if (position < 1 || head == nullptr) {
        cout << "Invalid position or empty list.\n";
        return;
    }
    Node* current = head;
    for (int i = 1; i < position && current->next != head; i++)
        current = current->next;

    if (position > 1 && current->next == head && position != 1) {
        // The last node is valid only when the requested position is reached.
        int count = 1;
        Node* temp = head;
        while (temp->next != head) { count++; temp = temp->next; }
        if (position > count) {
            cout << "Position does not exist.\n";
            return;
        }
    }

    current->data = newValue;
    cout << "Node updated.\n";
}

int countNodes(Node* head) {
    if (head == nullptr) return 0;
    int count = 0;
    Node* current = head;
    do {
        count++;
        current = current->next;
    } while (current != head);
    return count;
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

void clearList(Node*& head) {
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
}

int main() {
    Node* head = nullptr;
    int choice, value, position, newValue;

    do {
        cout << "\n--- TASK 2: CIRCULAR LINKED LIST ---\n"
             << "1. Add node at end\n2. Delete from beginning\n"
             << "3. Delete from end\n4. Delete from position\n"
             << "5. Search value\n6. Update value\n7. Count nodes\n"
             << "8. Display list\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: "; cin >> value;
            insertAtEnd(head, value);
            break;
        case 2: deleteFromBeginning(head); break;
        case 3: deleteFromEnd(head); break;
        case 4:
            cout << "Enter position (starts at 1): "; cin >> position;
            deleteFromPosition(head, position);
            break;
        case 5:
            cout << "Enter value to search: "; cin >> value;
            search(head, value);
            break;
        case 6:
            cout << "Enter position and new value: "; cin >> position >> newValue;
            update(head, position, newValue);
            break;
        case 7: cout << "Total nodes: " << countNodes(head) << '\n'; break;
        case 8: display(head); break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    clearList(head);
    return 0;
}
