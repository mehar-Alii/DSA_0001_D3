#include <iostream>
#include<string>
using namespace std;

/*
 * Task_05: Library Book Reservation & Priority System
 * Priority: Defines Priority enum (RESEARCH, ASSIGNMENT, CASUAL) and PriorityName().
 * ReservationList: Manages students in a sorted list ordered by priority and arrival ticket.
 * Book Class: Encapsulates title and ReservationList, handling reserves, cancellations, and returns.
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


enum Priority { RESEARCH = 1, ASSIGNMENT = 2, CASUAL = 3 };
 
const char* PriorityName(Priority p) {
    switch (p) {
    case RESEARCH:   return "Research";
    case ASSIGNMENT: return "Assignment";
    default:         return "Casual reading";
    }
}
 
struct Student {
    std::string name;
    Priority priority;
    int ticket;         
 
    Student(const std::string& n = "", Priority p = CASUAL, int t = 0)
        : name(n), priority(p), ticket(t) {}
};

class ReservationList {
private:
    Node<Student>* head;
    int count;
    int nextTicket;   

    static bool Before(const Student& a, const Student& b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.ticket < b.ticket;
    }

    void InsertSorted(Node<Student>* n) {
        if (head == nullptr || Before(n->data, head->data)) {   
            n->next = head;
            head = n;
            return;
        }
        Node<Student>* p = head;
        while (p->next != nullptr && !Before(n->data, p->next->data)) p = p->next;
        n->next = p->next;                             
        p->next = n;
    }

    Node<Student>* Detach(const std::string& name) {
        Node<Student>* prev = nullptr;
        Node<Student>* cur = head;
        while (cur != nullptr && cur->data.name != name) { prev = cur; cur = cur->next; }
        if (cur == nullptr) return nullptr;
        if (prev == nullptr) head = cur->next;
        else prev->next = cur->next;
        cur->next = nullptr;
        return cur;
    }

public:
    ReservationList() : head(nullptr), count(0), nextTicket(1) {}

    ~ReservationList() {
        while (head != nullptr) {
            Node<Student>* t = head;
            head = head->next;
            delete t;
        }
    }

    ReservationList(const ReservationList&) = delete;
    ReservationList& operator=(const ReservationList&) = delete;

    bool Contains(const std::string& name) const {
        for (Node<Student>* p = head; p != nullptr; p = p->next)
            if (p->data.name == name) return true;
        return false;
    }

    int Position(const std::string& name) const {
        int pos = 1;
        for (Node<Student>* p = head; p != nullptr; p = p->next, pos++)
            if (p->data.name == name) return pos;
        return 0;
    }

    bool AddStudent(const std::string& name, Priority priority = CASUAL) {
        if (Contains(name)) return false;
        Node<Student>* n = new Node<Student>(Student(name, priority, nextTicket++));
        InsertSorted(n);
        count++;
        return true;
    }

    bool RemoveStudent(const std::string& name) {
        Node<Student>* n = Detach(name);
        if (n == nullptr) return false;
        delete n;
        count--;
        return true;
    }

    bool UpdatePriority(const std::string& name, Priority newPriority) {
        Node<Student>* n = Detach(name);
        if (n == nullptr) return false;
        n->data.priority = newPriority;
        InsertSorted(n);            
        return true;
    }

    bool RemoveFront(Student& out) {
        if (head == nullptr) return false;
        Node<Student>* t = head;
        out = t->data;
        head = head->next;
        delete t;
        count--;
        return true;
    }

    int Count() const { return count; }
    bool IsEmpty() const { return head == nullptr; }

    void Display() const {
        if (head == nullptr) { std::cout << "    (no reservations)" << std::endl; return; }
        int place = 1;
        for (Node<Student>* p = head; p != nullptr; p = p->next, place++)
            std::cout << "    " << place << ". " << p->data.name
                      << "  [" << PriorityName(p->data.priority) << "]" << std::endl;
    }
};

class Book {
private:
    std::string title;
    ReservationList queue;
 
public:
    explicit Book(const std::string& t) : title(t) {}
 
    const std::string& Title() const { return title; }
 
    void Reserve(const std::string& student, Priority p = CASUAL) {
        if (queue.AddStudent(student, p))
            std::cout << student << " reserved \"" << title << "\" as " << PriorityName(p)
                      << " (place " << queue.Position(student) << ")." << std::endl;
        else
            std::cout << student << " already has a reservation for \"" << title << "\"." << std::endl;
    }
 
    void Cancel(const std::string& student) {
        if (queue.RemoveStudent(student))
            std::cout << student << " cancelled the reservation for \"" << title << "\"." << std::endl;
        else
            std::cout << student << " has no reservation for \"" << title << "\"." << std::endl;
    }
 
    void ChangePriority(const std::string& student, Priority p) {
        int before = queue.Position(student);
        if (before == 0) {
            std::cout << student << " has no reservation for \"" << title << "\"." << std::endl;
            return;
        }
        queue.UpdatePriority(student, p);
        int after = queue.Position(student);
        std::cout << student << "'s priority is now " << PriorityName(p)
                  << ": place " << before << " -> " << after << "." << std::endl;
    }
 
    void ShowReservations() const {
        std::cout << "  \"" << title << "\" - " << queue.Count() << " waiting:" << std::endl;
        queue.Display();
    }
 
    int Count() const { return queue.Count(); }
 
    void ReturnBook() {
        Student next;
        if (queue.RemoveFront(next))
            std::cout << "\"" << title << "\" returned. Now given to " << next.name
                      << " (" << PriorityName(next.priority) << ")." << std::endl;
        else
            std::cout << "\"" << title << "\" returned. Nobody is waiting, it is available." << std::endl;
    }
};

int main() {
    Book dsa("Data Structures in C++");
    Book os("Operating System Concepts");
 
    cout << "=== Students reserve books (priority is optional) ===" << endl;
    dsa.Reserve("Ayesha", ASSIGNMENT);
    dsa.Reserve("Bilal");            
    dsa.Reserve("Sara", CASUAL);
    dsa.Reserve("Usman", RESEARCH); 
    dsa.Reserve("Hina", ASSIGNMENT);         
    dsa.Reserve("Ayesha", RESEARCH);       
 
    os.Reserve("Zain", CASUAL);
    os.Reserve("Maria", ASSIGNMENT);
    os.Reserve("Bilal", RESEARCH);          
 
    cout << "\n=== Reservation lists (each book has its own queue) ===" << endl;
    dsa.ShowReservations();
    os.ShowReservations();
 
    cout << "\n=== Update priority: Sara casual -> research ===" << endl;
    dsa.ChangePriority("Sara", RESEARCH);  
    dsa.ShowReservations();
 
    cout << "\n=== Update priority: Usman research -> casual (moves down) ===" << endl;
    dsa.ChangePriority("Usman", CASUAL);
    dsa.ShowReservations();
 
    cout << "\n=== Update priority for a student who is not in the queue ===" << endl;
    dsa.ChangePriority("Zain", RESEARCH);
 
    cout << "\n=== Cancellations ===" << endl;
    dsa.Cancel("Hina");
    dsa.Cancel("Kamran");                 
    dsa.ShowReservations();
    cout << "Count for \"" << dsa.Title() << "\": " << dsa.Count() << endl;
    cout << "Count for \"" << os.Title() << "\": " << os.Count() << endl;
 
    cout << "\n=== Book returned: front student is served automatically ===" << endl;
    dsa.ReturnBook();
    dsa.ShowReservations();
    dsa.ReturnBook();
    dsa.ShowReservations();
 
    cout << "\n=== The other book's queue is unaffected ===" << endl;
    os.ShowReservations();
    os.ReturnBook();
    os.ShowReservations();
 
    cout << "\n=== Returning books until the queue is empty ===" << endl;
    dsa.ReturnBook();
    dsa.ReturnBook();
    dsa.ReturnBook();                 
    dsa.ShowReservations();
 
    return 0;
}