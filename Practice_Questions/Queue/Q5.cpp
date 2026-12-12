#include <iostream>
#include "Queue.h"
using namespace std;

int main()
{
    int n = 5;

    Queue1<string> q;

    q.push("1");

    for (int i = 1; i <= n; i++)
    {
        string x = q.front();
        q.pop();

        cout << x << " ";

        q.push(x + "0");
        q.push(x + "1");
    }

    return 0;
}