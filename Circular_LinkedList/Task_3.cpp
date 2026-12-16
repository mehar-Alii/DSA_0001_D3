// Task 3: Student Record Management System using Circular Linked List
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


struct Node {
    int rollNumber;
    string name;
    float marks;
    Node* next;
};

void insertBeginning(Node*& head, int roll, const string& name, float marks) {
    Node* newNode = new Node{roll, name, marks, nullptr};
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }
    Node* tail = head;
    while (tail->next != head) tail = tail->next;
    newNode->next = head;
    tail->next = newNode;
    head = newNode;
}

void insertEnd(Node*& head, int roll, const string& name, float marks) {
    Node* newNode = new Node{roll, name, marks, nullptr};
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

void insertAfterRoll(Node*& head, int targetRoll, int roll,
                     const string& name, float marks) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }
    Node* current = head;
    do {
        if (current->rollNumber == targetRoll) {
            Node* newNode = new Node{roll, name, marks, current->next};
            current->next = newNode;
            cout << "Student inserted.\n";
            return;
        }
        current = current->next;
    } while (current != head);
    cout << "Roll number not found.\n";
}

void deleteStudent(Node*& head, int roll) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }

    Node* current = head;
    Node* previous = nullptr;
    do {
        if (current->rollNumber == roll) {
            if (current == head && current->next == head) {
                delete current;
                head = nullptr;
            } else if (current == head) {
                Node* tail = head;
                while (tail->next != head) tail = tail->next;
                head = head->next;
                tail->next = head;
                delete current;
            } else {
                previous->next = current->next;
                delete current;
            }
            cout << "Student record deleted.\n";
            return;
        }
        previous = current;
        current = current->next;
    } while (current != head);

    cout << "Student roll number not found.\n";
}

void displayStudents(Node* head) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }
    cout << left << setw(15) << "Roll Number"
         << setw(25) << "Name" << "Marks\n";
    cout << "-----------------------------------------------\n";
    Node* current = head;
    do {
        cout << left << setw(15) << current->rollNumber
             << setw(25) << current->name
             << fixed << setprecision(2) << current->marks << '\n';
        current = current->next;
    } while (current != head);
}

void searchStudent(Node* head, int roll) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }
    Node* current = head;
    do {
        if (current->rollNumber == roll) {
            cout << "Roll Number: " << current->rollNumber
                 << "\nName: " << current->name
                 << "\nMarks: " << current->marks << '\n';
            return;
        }
        current = current->next;
    } while (current != head);
    cout << "Student not found.\n";
}

void updateStudent(Node* head, int roll) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }
    Node* current = head;
    do {
        if (current->rollNumber == roll) {
            int choice;
            cout << "1. Update name\n2. Update marks\nChoice: ";
            cin >> choice;
            if (choice == 1) {
                cout << "Enter new name: ";
                getline(cin >> ws, current->name);
            } else if (choice == 2) {
                cout << "Enter new marks: ";
                cin >> current->marks;
            } else {
                cout << "Invalid choice.\n";
                return;
            }
            cout << "Student record updated.\n";
            return;
        }
        current = current->next;
    } while (current != head);
    cout << "Student not found.\n";
}

void showStatistics(Node* head) {
    if (head == nullptr) {
        cout << "No student records exist.\n";
        return;
    }
    Node* current = head;
    float highest = head->marks, lowest = head->marks, total = 0;
    int count = 0;
    do {
        if (current->marks > highest) highest = current->marks;
        if (current->marks < lowest) lowest = current->marks;
        total += current->marks;
        count++;
        current = current->next;
    } while (current != head);

    cout << "Highest marks: " << highest
         << "\nLowest marks: " << lowest
         << "\nAverage marks: " << total / count << '\n';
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
    int choice, roll, targetRoll;
    string name;
    float marks;

    do {
        cout << "\n--- TASK 3: STUDENT RECORDS ---\n"
             << "1. Insert at beginning\n2. Insert at end\n"
             << "3. Insert after roll number\n4. Delete by roll number\n"
             << "5. Display all students\n6. Search student\n"
             << "7. Update student\n8. Show marks statistics\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
        case 2:
            cout << "Enter roll number: "; cin >> roll;
            cout << "Enter name: "; getline(cin >> ws, name);
            cout << "Enter marks: "; cin >> marks;
            if (choice == 1) insertBeginning(head, roll, name, marks);
            else insertEnd(head, roll, name, marks);
            break;
        case 3:
            cout << "Enter existing roll number to insert after: "; cin >> targetRoll;
            cout << "Enter new roll number: "; cin >> roll;
            cout << "Enter name: "; getline(cin >> ws, name);
            cout << "Enter marks: "; cin >> marks;
            insertAfterRoll(head, targetRoll, roll, name, marks);
            break;
        case 4:
            cout << "Enter roll number to delete: "; cin >> roll;
            deleteStudent(head, roll);
            break;
        case 5: displayStudents(head); break;
        case 6:
            cout << "Enter roll number to search: "; cin >> roll;
            searchStudent(head, roll);
            break;
        case 7:
            cout << "Enter roll number to update: "; cin >> roll;
            updateStudent(head, roll);
            break;
        case 8: showStatistics(head); break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    clearList(head);
    return 0;
}
