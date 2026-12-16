
#include <iostream>
using namespace std;

template <class T>
struct DNode {
    T data;
    DNode<T>* next;
    DNode<T>* prev;
};

template <class T>
DNode<T>* insertBeginning(DNode<T>* head, T value) {
    DNode<T>* node = new DNode<T>{value, head, nullptr};
    if (head != nullptr) head->prev = node;
    return node;
}

template <class T>
DNode<T>* insertEnd(DNode<T>* head, T value) {
    if (head == nullptr)
        return new DNode<T>{value, nullptr, nullptr};

    head->next = insertEnd(head->next, value);
    head->next->prev = head;
    return head;
}

template <class T>
int listLength(DNode<T>* head) {
    if (head == nullptr) return 0;
    return 1 + listLength(head->next);
}

template <class T>
DNode<T>* insertAtPosition(DNode<T>* head, T value, int position) {
    if (position < 1 || position > listLength(head) + 1) {
        cout << "Invalid position.\\n";
        return head;
    }
    if (position == 1) return insertBeginning(head, value);
    if (head == nullptr) {
        cout << "Invalid position.\n";
        return nullptr;
    }

    head->next = insertAtPosition(head->next, value, position - 1);
    if (head->next != nullptr) head->next->prev = head;
    return head;
}

template <class T>
DNode<T>* deleteByValue(DNode<T>* head, T value) {
    if (head == nullptr) return nullptr;

    if (head->data == value) {
        DNode<T>* nextNode = head->next;
        if (nextNode != nullptr) nextNode->prev = nullptr;
        delete head;
        return nextNode;
    }

    head->next = deleteByValue(head->next, value);
    if (head->next != nullptr) head->next->prev = head;
    return head;
}

template <class T>
DNode<T>* deleteAtPosition(DNode<T>* head, int position) {
    if (head == nullptr || position < 1) return head;

    if (position == 1) {
        DNode<T>* nextNode = head->next;
        if (nextNode != nullptr) nextNode->prev = nullptr;
        delete head;
        return nextNode;
    }

    head->next = deleteAtPosition(head->next, position - 1);
    if (head->next != nullptr) head->next->prev = head;
    return head;
}

template <class T>
int searchRecursive(DNode<T>* head, T value, int position = 1) {
    if (head == nullptr) return -1;
    if (head->data == value) return position;
    return searchRecursive(head->next, value, position + 1);
}

template <class T>
void printForward(DNode<T>* head) {
    if (head == nullptr) {
        cout << "NULL\n";
        return;
    }
    cout << head->data << " <-> ";
    printForward(head->next);
}

template <class T>
void printReverse(DNode<T>* tail) {
    if (tail == nullptr) {
        cout << "NULL\n";
        return;
    }
    cout << tail->data << " <-> ";
    printReverse(tail->prev);
}

// Compare front and rear nodes, moving both toward the centre.
template <class T>
bool palindromeCheck(DNode<T>* left, DNode<T>* right) {
    if (left == nullptr || right == nullptr || left == right)
        return true;
    if (left->next == right)
        return left->data == right->data;
    if (left->data != right->data)
        return false;
    return palindromeCheck(left->next, right->prev);
}

template <class T>
DNode<T>* getTail(DNode<T>* head) {
    if (head == nullptr || head->next == nullptr) return head;
    return getTail(head->next);
}

template <class T>
void clearList(DNode<T>* head) {
    if (head == nullptr) return;
    DNode<T>* nextNode = head->next;
    delete head;
    clearList(nextNode);
}

int main() {
    DNode<int>* head = nullptr;
    int choice, value, position;

    do {
        cout << "\n--- TASK 6: RECURSIVE DOUBLY LINKED LIST ---\n"
             << "1. Insert at beginning\n2. Insert at end\n"
             << "3. Insert at position\n4. Delete by value\n"
             << "5. Delete at position\n6. Search\n"
             << "7. Print forward\n8. Print reverse\n"
             << "9. Check palindrome\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Value: "; cin >> value;
            head = insertBeginning(head, value);
            break;
        case 2:
            cout << "Value: "; cin >> value;
            head = insertEnd(head, value);
            break;
        case 3:
            cout << "Value and position: "; cin >> value >> position;
            if (position < 1) cout << "Invalid position.\n";
            else head = insertAtPosition(head, value, position);
            break;
        case 4:
            cout << "Value to delete: "; cin >> value;
            if (searchRecursive(head, value) == -1)
                cout << "Value not found.\n";
            else head = deleteByValue(head, value);
            break;
        case 5:
            cout << "Position to delete: "; cin >> position;
            if (position < 1 || searchRecursive(head, value) == -2)
                cout << "Invalid position.\n";
            else head = deleteAtPosition(head, position);
            break;
        case 6:
            cout << "Value to search: "; cin >> value;
            position = searchRecursive(head, value);
            if (position == -1) cout << "Not found.\n";
            else cout << "Found at position " << position << ".\n";
            break;
        case 7:
            printForward(head);
            break;
        case 8:
            printReverse(getTail(head));
            break;
        case 9:
            cout << (palindromeCheck(head, getTail(head))
                     ? "Palindrome\n" : "Not a palindrome\n");
            break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
        if (choice >= 1 && choice <= 5) {
            cout << "Current list: ";
            printForward(head);
        }
    } while (choice != 0);

    clearList(head);
    return 0;
}
