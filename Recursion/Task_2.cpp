// Task 2: Palindrome Check using Recursion
#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(const string& str, int left, int right) {
    if (left >= right)             // All pairs matched
        return true;

    if (str[left] != str[right])   // Mismatch
        return false;

    return isPalindrome(str, left + 1, right - 1);
}

int main() {
    string text;
    cout << "Enter a word: ";
    getline(cin, text);

    if (isPalindrome(text, 0, static_cast<int>(text.length()) - 1))
        cout << "Palindrome\n";
    else
        cout << "Not a palindrome\n";

    return 0;
}
