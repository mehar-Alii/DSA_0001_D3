// Task 4: Round-Robin CPU Scheduling using Circular Linked List
#include <iostream>
using namespace std;



struct Node {
    int processID;
    int burstTime;
    Node* next;
};

void insertProcess(Node*& head, int processID, int burstTime) {
    if (burstTime <= 0) {
        cout << "Burst time must be greater than zero.\n";
        return;
    }
    Node* newNode = new Node{processID, burstTime, nullptr};
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }
    Node* tail = head;
    while (tail->next != head) tail = tail->next;
    tail->next = newNode;
    newNode->next = head;
    cout << "Process added.\n";
}

void displayProcesses(Node* head) {
    if (head == nullptr) {
        cout << "No processes in the queue.\n";
        return;
    }
    cout << "Process ID\tRemaining Burst Time\n";
    Node* current = head;
    do {
        cout << current->processID << "\t\t" << current->burstTime << '\n';
        current = current->next;
    } while (current != head);
}

void removeProcess(Node*& head, int processID) {
    if (head == nullptr) {
        cout << "No processes available.\n";
        return;
    }
    Node* current = head;
    Node* previous = nullptr;
    do {
        if (current->processID == processID) {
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
            cout << "Process removed.\n";
            return;
        }
        previous = current;
        current = current->next;
    } while (current != head);
    cout << "Process ID not found.\n";
}

void executeRoundRobin(Node*& head, int timeQuantum) {
    if (head == nullptr) {
        cout << "No processes available for execution.\n";
        return;
    }
    if (timeQuantum <= 0) {
        cout << "Time quantum must be greater than zero.\n";
        return;
    }

    cout << "\nExecution order:\n";
    while (head != nullptr) {
        Node* current = head;
        Node* previous = nullptr;
        while (current->next != head) {
            previous = current;
            current = current->next;
        }
        // 'current' is the tail. 'previous' is the node before the tail.
        // Use the tail as the predecessor of head for safe circular deletion.
        Node* predecessor = current;

        current = head;
        do {
            int usedTime = (current->burstTime < timeQuantum)
                               ? current->burstTime : timeQuantum;
            current->burstTime -= usedTime;
            cout << "P" << current->processID << " runs for "
                 << usedTime << " unit(s). Remaining: "
                 << current->burstTime << '\n';

            if (current->burstTime == 0) {
                int finishedID = current->processID;
                if (current == head && current->next == head) {
                    delete current;
                    head = nullptr;
                    cout << "P" << finishedID << " completed and removed.\n";
                    return;
                }

                if (current == head) {
                    Node* tail = head;
                    while (tail->next != head) tail = tail->next;
                    head = head->next;
                    tail->next = head;
                    delete current;
                    current = head;
                    cout << "P" << finishedID << " completed and removed.\n";
                    break;
                } else {
                    predecessor->next = current->next;
                    Node* nextNode = current->next;
                    delete current;
                    current = nextNode;
                    cout << "P" << finishedID << " completed and removed.\n";
                    break;
                }
            }

            predecessor = current;
            current = current->next;
        } while (current != head);

        if (head != nullptr) {
            cout << "Remaining processes after this round:\n";
            displayProcesses(head);
            cout << "-----------------------------\n";
        }
    }
    cout << "All processes have completed.\n";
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
    int choice, processID, burstTime, timeQuantum;

    do {
        cout << "\n--- TASK 4: ROUND-ROBIN SCHEDULER ---\n"
             << "1. Add process\n2. Display processes\n"
             << "3. Execute Round-Robin\n4. Remove process\n0. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter process ID: "; cin >> processID;
            cout << "Enter burst time: "; cin >> burstTime;
            insertProcess(head, processID, burstTime);
            break;
        case 2: displayProcesses(head); break;
        case 3:
            cout << "Enter time quantum: "; cin >> timeQuantum;
            executeRoundRobin(head, timeQuantum);
            break;
        case 4:
            cout << "Enter process ID to remove: "; cin >> processID;
            removeProcess(head, processID);
            break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    clearList(head);
    return 0;
}
