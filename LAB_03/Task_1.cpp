// L1S25BSCS0001 - Ghulam Mehar ALi
// Repository Link: https://github.com/mehar-Alii/Generic-data-structures/blob/main/Lab_3
#ifndef LIST_H
#define LIST_H

#include <iostream>

template <class Type>
class List {
protected:
    Type* arr;
    int maxSize;
    int currentSize;

public:
    List(int maxSize = 10, int currentSize = 0) {
        if (maxSize < 1) maxSize = 1;
        if (currentSize < 0) currentSize = 0;
        if (currentSize > maxSize) currentSize = maxSize;
        this->maxSize = maxSize;
        this->currentSize = currentSize;
        arr = new Type[this->maxSize]();
    }

    List(const List& other) {
        maxSize = other.maxSize;
        currentSize = other.currentSize;
        arr = new Type[maxSize]();
        for (int i = 0; i < currentSize; i++)
            arr[i] = other.arr[i];
    }

    virtual void addElementAtFirstIndex(Type) = 0;  
    virtual void addElementAtLastIndex(Type) = 0;   
    virtual Type removeElementFromEnd() = 0;        
    virtual void removeElementFromStart() = 0;      

    virtual ~List() {
        delete[] arr;
        arr = nullptr;
    }
};

#endif