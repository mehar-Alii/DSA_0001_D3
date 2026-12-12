#include <iostream>
#include "Queue.h"
using namespace std;

int main()
{
    string str = "aabc";

    int freq[256] = {0};

    Queue1<char> q;

    for (int i = 0; i < str.length(); i++)
    {
        char ch = str[i];

        freq[ch]++;
        q.push(ch);

        while (!q.isEmpty() && freq[q.front()] > 1)
        {
            q.pop();
        }

        if (q.isEmpty())
            cout << "- ";
        else
            cout << q.front() << " ";
    }

    return 0;
}