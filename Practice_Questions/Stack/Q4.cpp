#include <iostream>
#include <stack>
using namespace std;

int main()
{
    string exp = "23*54*+";

    stack<int> s;

    for (int i = 0; i < exp.length(); i++)
    {
        if (exp[i] >= '0' && exp[i] <= '9')
        {
            s.push(exp[i] - '0');
        }
        else
        {
            int b = s.top();
            s.pop();

            int a = s.top();
            s.pop();

            int result;

            if (exp[i] == '+')
                result = a + b;
            else if (exp[i] == '-')
                result = a - b;
            else if (exp[i] == '*')
                result = a * b;
            else
                result = a / b;

            s.push(result);
        }
    }

    cout << "Answer: " << s.top();

    return 0;
}