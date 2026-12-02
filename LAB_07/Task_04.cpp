#include <iostream>
#include<string>
using namespace std;

/*
 * Task_04: Patient Queue Management System
 *  Structures: Uses a Patient struct and PatientQueue class tracking head, tail, and count.
 *  Operations: AddPatient checks duplicate IDs and appends in O(1) via tail; RemovePatient unlinks nodes.
 *  Workflow: Simulates hospital queue handling arrivals, rejections, and dynamic re-attachments.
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


struct Patient {
    int id;
    std::string name;
};

class PatientQueue {
private:
    Node<Patient>* head; 
    Node<Patient>* tail;   
    int count;            

public:
    PatientQueue() : head(nullptr), tail(nullptr), count(0) {}

    ~PatientQueue() {
        while (head != nullptr) {
            Node<Patient>* t = head;
            head = head->next;
            delete t;
        }
        tail = nullptr;
        count = 0;
    }

    PatientQueue(const PatientQueue&) = delete;
    PatientQueue& operator=(const PatientQueue&) = delete;

    bool Contains(int id) const {
        for (Node<Patient>* p = head; p != nullptr; p = p->next)
            if (p->data.id == id) return true;
        return false;
    }

    bool AddPatient(int id, const std::string& name) {
        if (Contains(id)) return false;
        Patient pt = { id, name };
        Node<Patient>* n = new Node<Patient>(pt);
        if (head == nullptr) { head = tail = n; }    
        else { tail->next = n; tail = n; }      
        count++;
        return true;
    }

    bool RemovePatient(int id) {
        Node<Patient>* prev = nullptr;
        Node<Patient>* cur = head;
        while (cur != nullptr && cur->data.id != id) { prev = cur; cur = cur->next; }
        if (cur == nullptr) return false;          
        if (prev == nullptr) head = cur->next;
        else prev->next = cur->next;              
        if (cur == tail) tail = prev;             
        delete cur;
        count--;
        return true;
    }

    // O(1)
    int Count() const { return count; }
    bool IsEmpty() const { return head == nullptr; }

    // O(n): show patients in order of arrival.
    void Display() const {
        if (head == nullptr) { std::cout << "  (no patients waiting)" << std::endl; return; }
        int place = 1;
        for (Node<Patient>* p = head; p != nullptr; p = p->next, place++)
            std::cout << "  " << place << ". [ID " << p->data.id << "] "
                      << p->data.name << std::endl;
    }
};



static void Arrive(PatientQueue& q, int id, const string& name) {
    if (q.AddPatient(id, name)) cout << name << " (ID " << id << ") joined the queue." << endl;
    else cout << "ID " << id << " is already in the queue, " << name << " not added." << endl;
}

static void Cancel(PatientQueue& q, int id) {
    if (q.RemovePatient(id)) cout << "Patient ID " << id << " cancelled and was removed." << endl;
    else cout << "Patient ID " << id << " is not in the queue, nothing removed." << endl;
}

static void Show(const PatientQueue& q) {
    cout << "Current queue (" << q.Count() << " waiting):" << endl;
    q.Display();
}

int main() {
    PatientQueue queue;

    cout << "=== Empty queue ===" << endl;
    Show(queue);

    cout << "\n=== Patients arrive ===" << endl;
    Arrive(queue, 101, "Ayesha Khan");
    Arrive(queue, 102, "Bilal Ahmed");
    Arrive(queue, 103, "Sara Malik");
    Arrive(queue, 104, "Usman Tariq");
    Arrive(queue, 105, "Hina Raza");
    Show(queue);

    cout << "\n=== Duplicate ID is rejected ===" << endl;
    Arrive(queue, 103, "Someone Else");
    cout << "Patients in queue: " << queue.Count() << endl;

    cout << "\n=== Middle patient cancels (ID 103) ===" << endl;
    Cancel(queue, 103);
    Show(queue);

    cout << "\n=== First patient cancels (ID 101) ===" << endl;
    Cancel(queue, 101);
    Show(queue);

    cout << "\n=== Last patient cancels (ID 105), then a new patient arrives ===" << endl;
    Cancel(queue, 105);
    Arrive(queue, 106, "Zain Abbas");      // must attach after the NEW last patient
    Show(queue);

    cout << "\n=== Cancelling someone who is not in the queue ===" << endl;
    Cancel(queue, 999);
    Show(queue);

    cout << "\n=== Everyone cancels ===" << endl;
    Cancel(queue, 102);
    Cancel(queue, 104);
    Cancel(queue, 106);
    Show(queue);

    cout << "\n=== A patient arrives at the empty queue ===" << endl;
    Arrive(queue, 107, "Maria Siddiqui");
    Show(queue);

    return 0;
}