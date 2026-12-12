
#include <iostream>
#include "myLinkedList.h"
#include "Node.h"
using namespace std;

class MyList : public myLinkedList<int>
{
public:
    Node<int>* getHead()
    {
        return first;
    }
};

bool detectLoop(MyList& list)
{
    Node<int>* slow = list.getHead();
    Node<int>* fast = list.getHead();

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

int main()
{
    MyList list;

    list.insertAtLast(10);
    list.insertAtLast(20);
    list.insertAtLast(30);
    list.insertAtLast(40);

    Node<int>* head = list.getHead();

    // Create a loop
    head->next->next->next->next = head->next;

    if (detectLoop(list))
        cout << "Loop Exists";
    else
        cout << "No Loop";

    // Remove loop before destructor
    head->next->next->next->next = nullptr;

    return 0;
}
