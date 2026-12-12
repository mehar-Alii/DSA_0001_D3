#include <iostream>
#include "Queue.h"
using namespace std;

bool isEqual(Queue1<int> q1, Queue1<int> q2)
{
    if (q1.size() != q2.size())
        return false;

    while (!q1.isEmpty())
    {
        if (q1.front() != q2.front())
            return false;

        q1.pop();
        q2.pop();
    }

    return true;
}

int main()
{
    Queue1<int> q1, q2;

    q1.push(10);
    q1.push(20);
    q1.push(30);

    q2.push(10);
    q2.push(20);
    q2.push(30);

    if (isEqual(q1, q2))
        cout << "Queues are equal";
    else
        cout << "Queues are not equal";

    return 0;
}