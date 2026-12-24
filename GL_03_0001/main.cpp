#include "GL_03.h"
#include <limits>

int main() {
    CircularLL c;
    int choice;
    cout << "============================\n THE JOSEPHUS PROBLEM\n============================\n";
    while (true) {
        cout << "\nMENU:\n1. Start Game\n2. Exit\nEnter choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            continue;
        }
        if (choice == 1) {
            c.startGame();
            if (cin.fail() && !cin.eof()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
            }
        } else if (choice == 2) {
            cout << "Goodbye!\n";
            break;
        } else cout << "Invalid choice.\n";
    }
    return 0;
}
