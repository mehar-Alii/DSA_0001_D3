#include <iostream>
#include "TextEditor.h"
using namespace std;

int main() {
    TextEditor editor;
    int choice;
    char character;
    do {
        cout << "\n1. Type character\n2. Delete last character\n3. Undo\n4. Redo\n5. Show text\n6. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
        case 1: cout << "Character: "; cin >> character; editor.type(character); break;
        case 2: editor.deleteCharacter(); break;
        case 3: editor.undo(); break;
        case 4: editor.redo(); break;
        case 5: editor.display(); break;
        case 6: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);
    return 0;
}