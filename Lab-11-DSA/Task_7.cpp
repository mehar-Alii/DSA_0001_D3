#include <iostream>
#include <vector>
#include <utility>
using namespace std;

// Find the index of the largest element recursively.
int largestIndex(const vector<int>& a, int n) {
    if (n == 1) return 0;
    int previous = largestIndex(a, n - 1);
    return a[n - 1] > a[previous] ? n - 1 : previous;
}

// Include or exclude each remaining element recursively.
bool subsetSum(const vector<int>& a, int n, int target) {
    if (target == 0) return true;
    if (n == 0 || target < 0) return false;
    return subsetSum(a, n - 1, target - a[n - 1]) ||
           subsetSum(a, n - 1, target);
}

int magicNumber(vector<int>& a, int n) {
    if (n < 2) return -1;
    int index = largestIndex(a, n);
    int candidate = a[index];
    // Move the candidate outside the active array range.
    swap(a[index], a[n - 1]);
    if (subsetSum(a, n - 1, candidate)) return candidate;
    // Discard this candidate and try the next largest.
    return magicNumber(a, n - 1);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 0) return 1;
    vector<int> a(n);
    cout << "Enter positive integers: ";
    for (int i = 0; i < n; ++i) {
        if (!(cin >> a[i]) || a[i] <= 0) {
            cout << "Only positive integers are allowed.\n";
            return 1;
        }
    }
    cout << "Magic number: " << magicNumber(a, n) << '\n';
    return 0;
}
