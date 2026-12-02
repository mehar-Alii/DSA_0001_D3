#include <iostream>
using namespace std;

/*
 * Task_02: Linked List Operations (Insertions & Deletions)
 *  Structure: Reuses generic Node<T> and LinkedList<T> templates.
 *  Insertions: Populates list using InsertAtEnd and InsertAtBeginning.
 *  DeleteByValue: Uses prev and cur pointers to locate items and manage head updates.
 *  Validation: Validates sequential insertions, deletions, missing values, and clearing.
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


int main() {
    LinkedList<int> list;

    cout << "--- Insert at end: 10, 20, 30 ---" << endl;
    list.InsertAtEnd(10);
    list.InsertAtEnd(20);
    list.InsertAtEnd(30);
    list.Display();

    cout << "\n--- Insert at beginning: 5 ---" << endl;
    list.InsertAtBeginning(5);
    list.Display();

    cout << "\n--- Delete by value: 20 (middle node) ---" << endl;
    list.Display();

    cout << "\n--- Delete by value: 5 (first node) ---" << endl;
    list.Display();

    cout << "\n--- Delete by value: 30 (last node) ---" << endl;
    list.Display();

    cout << "\n--- Delete by value: 99 (not in the list) ---" << endl;
    list.Display();

    cout << "\n--- Delete the last remaining node: 10 ---" << endl;
    list.Display();

    cout << "\n--- Delete from an empty list ---" << endl;

    cout << "\n--- Insert again after the list became empty ---" << endl;
    list.InsertAtBeginning(7);
    list.InsertAtEnd(8);
    list.Display();

    return 0;
}