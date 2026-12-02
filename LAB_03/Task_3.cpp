//L1S25BSCS0001 - Ghulam Mehar ALi
#ifndef CUSTOMLIST_H
#define CUSTOMLIST_H

#include "MyList.h"
using namespace std;

template <typename Type>
class CustomList : public MyList<Type> {
private:
    static bool isPrime(long long n) {
        if (n < 2) return false;
        for (long long i = 2; i * i <= n; i++)
            if (n % i == 0) return false;
        return true;
    }

    static void reverseRange(Type* a, int len) {
        int i = 0, j = len - 1;
        while (i < j) {
            Type temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            i++;
            j--;
        }
    }

    void rotateRightRange(int start, int len, int k) {
        if (len <= 1) return;
        k %= len;
        if (k == 0) return;
        Type* a = this->arr + start;
        reverseRange(a, len);
        reverseRange(a, k);
        reverseRange(a + k, len - k);
    }

    void rotateLeftRange(int start, int len, int k) {
        if (len <= 1) return;   
        k %= len;
        if (k == 0) return;
        Type* a = this->arr + start;
        reverseRange(a, k);
        reverseRange(a + k, len - k);
        reverseRange(a, len);
    }

public:
    CustomList(int maxSize = 10, int currentSize = 0)
        : MyList<Type>(maxSize, currentSize) {}

    CustomList(const CustomList& other) : MyList<Type>(other) {}

    ~CustomList() {}

    Type sum_ofPrime() const {
        Type sum = Type();
        for (int i = 0; i < this->currentSize; i++)
            if (isPrime(static_cast<long long>(this->arr[i])))
                sum += this->arr[i];
        return sum;
    }

    Type secondMaxEven() const {
        bool hasMax = false, hasSecond = false;
        Type mx = Type(), second = Type();
        for (int i = 0; i < this->currentSize; i++) {
            Type v = this->arr[i];
            if (static_cast<long long>(v) % 2 != 0) continue;
            if (!hasMax || v > mx) {
                if (hasMax) { second = mx; hasSecond = true; }
                mx = v; hasMax = true;
            } else if (v < mx && (!hasSecond || v > second)) {
                second = v; hasSecond = true;
            }
        }
        if (!hasSecond) {
            cout << "No second maximum even number exists.\n";
            return Type();
        }
        return second;
    }

    Type secondMinOdd() const {
        bool hasMin = false, hasSecond = false;
        Type mn = Type(), second = Type();
        for (int i = 0; i < this->currentSize; i++) {
            Type v = this->arr[i];
            if (static_cast<long long>(v) % 2 == 0) continue;
            if (!hasMin || v < mn) {
                if (hasMin) { second = mn; hasSecond = true; }
                mn = v; hasMin = true;
            } else if (v > mn && (!hasSecond || v < second)) {
                second = v; hasSecond = true;
            }
        }
        if (!hasSecond) {
            cout << "No second minimum odd number exists.\n";
            return Type();
        }
        return second;
    }

    void printDuplicates() const {
        bool found = false;
        cout << "Duplicates: ";
        for (int i = 0; i < this->currentSize; i++) {
            bool seenBefore = false;
            for (int j = 0; j < i; j++)
                if (this->arr[j] == this->arr[i]) { seenBefore = true; break; }
            if (seenBefore) continue;

            int count = 1;
            for (int j = i + 1; j < this->currentSize; j++)
                if (this->arr[j] == this->arr[i]) count++;
            if (count > 1) {
                cout << this->arr[i] << " ";
                found = true;
            }
        }
        if (!found) cout << "none";
        cout << "\n";
    }

    void rotateClockwaise(int r) {
        int n = this->currentSize;
        int firstLen = n / 2;
        int secondLen = n - firstLen;
        rotateRightRange(0, firstLen, r);
        rotateRightRange(firstLen, secondLen, r);
    }

    void rotateanitclockwaise(int rt) {
        int n = this->currentSize;
        int firstLen = n / 2;
        int secondLen = n - firstLen;
        rotateLeftRange(0, firstLen, rt);
        rotateLeftRange(firstLen, secondLen, rt);
    }

    void menu() {
        int choice, value, r;
        do {
            cout << "\n***** CustomList Menu *****\n"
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
                      << "12. Sum of prime numbers\n"
                      << "13. Second maximum even\n"
                      << "14. Second minimum odd\n"
                      << "15. Print duplicates\n"
                      << "16. Rotate halves clockwise\n"
                      << "17. Rotate halves anti-clockwise\n"
                      << "0.  Exit\n"
                      << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                cout << "Value: ";
                cin >> value;
                this->addElementAtFirstIndex(value);
                break;
            case 2:
                cout << "Value: ";
                cin >> value;
                this->addElementAtLastIndex(value);
                break;
            case 3:
                this->removeElementFromStart();
                break;
            case 4:
                if (this->empty())
                    cout << "List is empty. Nothing to remove.\n";
                else
                    cout << "Removed: " << this->removeElementFromEnd() << endl;
                break;
            case 5:
                cout << "Index: ";
                cin >> r;
                cout << "Value: ";
                cin >> value;
                if (this->insertAt(r, value))
                    cout << "Inserted.\n";
                else
                    cout << "Insertion failed (invalid index or list full).\n";
                break;
            case 6:
                if (this->empty())
                    cout << "List is empty.\n";
                else
                    cout << "Last: " << this->last() << endl;
                break;
            case 7:
                cout << "Value to search: ";
                cin >> value;
                if (this->search(value))
                    cout << "Found.\n";
                else
                    cout << "Not found.\n";
                break;
            case 8:
                cout << (this->empty() ? "Yes, empty.\n" : "No, not empty.\n");
                break;
            case 9:
                cout << (this->full() ? "Yes, full.\n" : "No, not full.\n");
                break;
            case 10:
                cout << "Size: " << this->size() << endl;
                break;
            case 11:
                this->display();
                break;
            case 12:
                cout << "Sum of primes: " << sum_ofPrime() << endl;
                break;
            case 13: {
                Type v = secondMaxEven();
                cout << "Second max even: " << v << endl;
                break;
            }
            case 14: {
                Type v = secondMinOdd();
                cout << "Second min odd: " << v << endl;
                break;
            }
            case 15:
                printDuplicates();
                break;
            case 16:
                cout << "Rotations (r): ";
                cin >> r;
                rotateClockwaise(r);
                this->display();
                break;
            case 17:
                cout << "Rotations (rt): ";
                cin >> r;
                rotateanitclockwaise(r);
                this->display();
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