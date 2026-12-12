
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

    Node<int>* getLast()
    {
        return last;
    }

    void connect(Node<int>* node)
    {
        last->next = node;
        last = node;

        while (last->next != nullptr)
            last = last->next;
    }

    void detachAfterHead()
    {
        if (first != nullptr)
        {
            first->next = nullptr;
            last = first;
        }
    }
};

Node<int>* findIntersection(MyList& a, MyList& b)
{
    Node<int>* p1 = a.getHead();
    Node<int>* p2 = b.getHead();

    while (p1 != p2)
    {
        if (p1 == nullptr)
            p1 = b.getHead();
        else
            p1 = p1->next;

        if (p2 == nullptr)
            p2 = a.getHead();
        else
            p2 = p2->next;
    }

    return p1;
}

int main()
{
    MyList a, b;

    a.insertAtLast(10);
    a.insertAtLast(20);

    b.insertAtLast(15);

    Node<int>* common = new Node<int>;
    common->data = 30;
    common->next = new Node<int>;
    common->next->data = 40;
    common->next->next = nullptr;

    a.connect(common);
    b.connect(common);

    Node<int>* result = findIntersection(a, b);

    if (result != nullptr)
        cout << "Intersection: " << result->data;
    else
        cout << "No Intersection";

    // Detach shared nodes from second list.
    b.detachAfterHead();

    return 0;
}
