//L1S25BSCS0001 - Ghulam Mehar ALi
#ifndef MYLIST_H
#define MYLIST_H

#include "List.h"
using namespace std;

template <typename Type>
class MyList : public List<Type> {
public:
    MyList(int maxSize = 10, int currentSize = 0)
        : List<Type>(maxSize, currentSize) {}

    MyList(const MyList& other) : List<Type>(other) {}

    ~MyList() {}

    void addElementAtFirstIndex(Type value) override {
        if (full()) {
            cout << "List is full. Cannot add.\n";
            return;
        }
        for (int i = this->currentSize; i > 0; i--)
            this->arr[i] = this->arr[i - 1];
        this->arr[0] = value;
        this->currentSize++;
    }

    void addElementAtLastIndex(Type value) override {
        if (full()) {
            cout << "List is full. Cannot add.\n";
            return;
        }
        this->arr[this->currentSize++] = value;
    }

    Type removeElementFromEnd() override {
        if (empty()) {
            cout << "List is empty. Nothing to remove.\n";
            return Type();
        }
        return this->arr[--this->currentSize];
    }

    void removeElementFromStart() override {
        if (empty()) {
            cout << "List is empty. Nothing to remove.\n";
            return;
        }
        for (int i = 0; i < this->currentSize - 1; i++)
            this->arr[i] = this->arr[i + 1];
        this->currentSize--;
    }

    bool empty() const { return this->currentSize == 0; }

    bool full() const { return this->currentSize == this->maxSize; }

    int size() const { return this->currentSize; }

    bool insertAt(int index, Type value) {
        if (full() || index < 0 || index > this->currentSize)
            return false;
        for (int i = this->currentSize; i > index; i--)
            this->arr[i] = this->arr[i - 1];
        this->arr[index] = value;
        this->currentSize++;
        return true;
    }

    Type last() const {
        if (empty()) {
            cout << "List is empty.\n";
            return Type();
        }
        return this->arr[this->currentSize - 1];
    }

    bool search(Type value) const {
        for (int i = 0; i < this->currentSize; i++)
            if (this->arr[i] == value)
                return true;
        return false;
    }

    void display() const {
        if (empty()) {
            cout << "List is empty.\n";
            return;
        }
        cout << "[ ";
        for (int i = 0; i < this->currentSize; i++)
            cout << this->arr[i] << " ";
        cout << "]\n";
    }

    void menu() {
        int choice, value, index;
        do {
            cout << "\n***** MyList Menu *****\n"
                      << "1.  Add at first index\n"
                      << "2.  Add at last index\n"
                      << "3.  Remove from start\n"
                      << "4.  Remove from end\n"
                      << "5.  Insert at index\n"
                      << "6.  Last element\n"
                      << "7.  Search\n"
                      << "8.  Is empty?\n"
                      << "9.  Is full?\n"
                      << "10. Size\n"
                      << "11. Display\n"
                      << "0.  Exit\n"
                      << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                cout << "Value: ";
                cin >> value;
                addElementAtFirstIndex(value);
                break;
            case 2:
                cout << "Value: ";
                cin >> value;
                addElementAtLastIndex(value);
                break;
            case 3:
                removeElementFromStart();
                break;
            case 4:
                if (empty())
                    cout << "List is empty. Nothing to remove.\n";
                else
                    cout << "Removed: " << removeElementFromEnd() << endl;
                break;
            case 5:
                cout << "Index: ";
                cin >> index;
                cout << "Value: ";
                cin >> value;
                if (insertAt(index, value))
                    cout << "Inserted.\n";
                else
                    cout << "Insertion failed (invalid index or list full).\n";
                break;
            case 6:
                if (empty())
                    cout << "List is empty.\n";
                else
                    cout << "Last: " << last() << endl;
                break;
            case 7:
                cout << "Value to search: ";
                cin >> value;
                if (search(value))
                    cout << "Found.\n";
                else
                    cout << "Not found.\n";
                break;
            case 8:
                cout << (empty() ? "Yes, empty.\n" : "No, not empty.\n");
                break;
            case 9:
                cout << (full() ? "Yes, full.\n" : "No, not full.\n");
                break;
            case 10:
                cout << "Size: " << size() << endl;
                break;
            case 11:
                display();
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
            }
        } while (choice != 0 && cin);
    }
};

#endif