#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H
#include <iostream>
#include <string>
using namespace std;

class TextEditor {
    string text;
    char* undoCharacters;
    char* redoCharacters;
    char* undoTypes;
    char* redoTypes;
    int undoTop, redoTop, capacity;
    void clearRedo() { redoTop = -1; }
public:
    TextEditor(int size = 1000) {
        capacity = size;
        undoCharacters = new char[capacity];
        redoCharacters = new char[capacity];
        undoTypes = new char[capacity];
        redoTypes = new char[capacity];
        undoTop = redoTop = -1;
    }
    ~TextEditor() {
        delete[] undoCharacters;
        delete[] redoCharacters;
        delete[] undoTypes;
        delete[] redoTypes;
    }
    void type(char c) {
        if (undoTop == capacity - 1) { cout << "History full.\n"; return; }
        text += c;
        undoTop++;
        undoCharacters[undoTop] = c;
        undoTypes[undoTop] = 'T';
        clearRedo();
    }
    void deleteCharacter() {
        if (text.empty()) { cout << "Nothing to delete.\n"; return; }
        if (undoTop == capacity - 1) { cout << "History full.\n"; return; }
        char c = text[text.size() - 1];
        text.erase(text.size() - 1, 1);
        undoTop++;
        undoCharacters[undoTop] = c;
        undoTypes[undoTop] = 'D';
        clearRedo();
    }
    void undo() {
        if (undoTop == -1) { cout << "Nothing to undo.\n"; return; }
        char c = undoCharacters[undoTop];
        char action = undoTypes[undoTop--];
        if (action == 'T') text.erase(text.size() - 1, 1);
        else text += c;
        redoTop++;
        redoCharacters[redoTop] = c;
        redoTypes[redoTop] = action;
    }
    void redo() {
        if (redoTop == -1) { cout << "Nothing to redo.\n"; return; }
        char c = redoCharacters[redoTop];
        char action = redoTypes[redoTop--];
        if (action == 'T') text += c;
        else text.erase(text.size() - 1, 1);
        undoTop++;
        undoCharacters[undoTop] = c;
        undoTypes[undoTop] = action;
    }
    void display() const { cout << "Current text: " << text << "\n"; }
};
#endif
