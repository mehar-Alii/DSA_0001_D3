#include <iostream>
#include<limits>
using namespace std;

/*
 * Task_03: Menu-Driven Interactive Linked List Program
 *  Structure: Employs the standard generic LinkedList<T> template.
 *  Input Handling: ReadInt safely processes integers and handles stream errors.
 *  Menu System: Run via a do-while loop providing interactive choices for insertion/deletion.
 *  Routing: Switch-case maps user choices to linked list functions with real-time status output.
 */

template <typename T>
class Node {
public:
    T data;       
    Node<T>* next;   
    Node(const T& value) : data(value), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;   
 
public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() { Clear(); }
 
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
 
    bool IsEmpty() const { return head == nullptr; }
 
    void InsertAtBeginning(const T& value) {
        Node<T>* n = new Node<T>(value);
        n->next = head;  
        head = n;         
    }
 
    void InsertAtEnd(const T& value) {
        Node<T>* n = new Node<T>(value);
        if (head == nullptr) { head = n; return; }   
        Node<T>* p = head;
        while (p->next != nullptr) p = p->next;     
        p->next = n;
    }
 
    void CreateNode(const T& value) { InsertAtEnd(value); }
 
    bool InsertAtPosition(int pos, const T& value) {
        if (pos < 1) return false;
        if (pos == 1) { InsertAtBeginning(value); return true; }
        Node<T>* p = head;
        for (int i = 1; i < pos - 1 && p != nullptr; i++) p = p->next;
        if (p == nullptr) return false;              
        Node<T>* n = new Node<T>(value);
        n->next = p->next;                       
        p->next = n;                                 
        return true;
    }
 
    bool DeleteAtBeginning() {
        if (head == nullptr) return false;
        Node<T>* t = head;
        head = head->next;
        delete t;
        return true;
    }
 
    bool DeleteAtEnd() {
        if (head == nullptr) return false;
        if (head->next == nullptr) {              
            delete head;
            head = nullptr;
            return true;
        }
        Node<T>* p = head;
        while (p->next->next != nullptr) p = p->next; 
        delete p->next;
        p->next = nullptr;
        return true;
    }
 
    bool DeleteByValue(const T& value) {
        Node<T>* prev = nullptr;
        Node<T>* cur = head;
        while (cur != nullptr && !(cur->data == value)) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;          
        if (prev == nullptr) head = cur->next;    
        else prev->next = cur->next;                
        delete cur;
        return true;
    }
 
    bool DeleteAtPosition(int pos) {
        if (pos < 1 || head == nullptr) return false;
        if (pos == 1) return DeleteAtBeginning();
        Node<T>* prev = head;                        
        for (int i = 1; i < pos - 1 && prev->next != nullptr; i++) prev = prev->next;
        if (prev->next == nullptr) return false;   
        Node<T>* target = prev->next;
        prev->next = target->next;                  
        delete target;
        return true;
    }
 
    int Search(const T& value) const {
        int pos = 1;
        for (Node<T>* p = head; p != nullptr; p = p->next, pos++)
            if (p->data == value) return pos;
        return -1;
    }
 
    int Count() const {
        int c = 0;
        for (Node<T>* p = head; p != nullptr; p = p->next) c++;
        return c;
    }
 
    void Display() const {
        if (head == nullptr) { std::cout << "List is empty." << std::endl; return; }
        for (Node<T>* p = head; p != nullptr; p = p->next)
            std::cout << p->data << " -> ";
        std::cout << "null" << std::endl;
    }
 
    void Clear() {
        while (head != nullptr) DeleteAtBeginning();
    }
};


static int ReadInt(const char* prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        if (cin.eof()) { cout << endl; exit(0); }
        cin.clear();                                     
        cin.ignore(numeric_limits<streamsize>::max(), '\n');     
        cout << "Invalid input, try again: ";
    }
    return x;
}
 
static void ShowMenu() {
    cout << "\n===== Singly Linked List Menu =====" << endl;
    cout << "1. Insert node at a specific position" << endl;
    cout << "2. Delete node at a specific position" << endl;
    cout << "3. Search for an element" << endl;
    cout << "4. Count total number of nodes" << endl;
    cout << "5. Display list" << endl;
    cout << "0. Exit" << endl;
}
 
int main() {
    LinkedList<int> list;
    int choice;
 
    do {
        ShowMenu();
        choice = ReadInt("Enter your choice: ");
 
        switch (choice) {
        case 1: {
            int value = ReadInt("Enter value to insert: ");
            int pos = ReadInt("Enter position: ");
            if (list.InsertAtPosition(pos, value))
                cout << value << " inserted at position " << pos << "." << endl;
            else
                cout << "Invalid position. Valid range is 1 to "
                     << list.Count() + 1 << "." << endl;
            list.Display();
            break;
        }
        case 2: {
            if (list.IsEmpty()) { cout << "List is empty, nothing to delete." << endl; break; }
            int pos = ReadInt("Enter position to delete: ");
            if (list.DeleteAtPosition(pos))
                cout << "Node at position " << pos << " deleted." << endl;
            else
                cout << "Invalid position. Valid range is 1 to "
                     << list.Count() << "." << endl;
            list.Display();
            break;
        }
        case 3: {
            int value = ReadInt("Enter value to search: ");
            int pos = list.Search(value);
            if (pos == -1) cout << value << " was not found in the list." << endl;
            else cout << value << " found at position " << pos << "." << endl;
            break;
        }
        case 4:
            cout << "Total number of nodes: " << list.Count() << endl;
            break;
        case 5:
            list.Display();
            break;
        case 0:
            cout << "Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice, please enter 0-5." << endl;
        }
    } while (choice != 0);
 
    return 0;
}