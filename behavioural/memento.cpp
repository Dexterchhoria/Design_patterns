#include <iostream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

// Memento
class EditorMemento {
private:
    string content;
    int cursorPosition;
    
    friend class TextEditor;
    
    EditorMemento(const string& c, int pos) 
        : content(c), cursorPosition(pos) {}
    
public:
    string getContent() const { return content; }
    int getCursorPosition() const { return cursorPosition; }
};

// Originator
class TextEditor {
private:
    string content;
    int cursorPosition;
    
public:
    TextEditor() : cursorPosition(0) {}
    
    void write(const string& text) {
        content += text;
        cursorPosition = content.length();
        cout << "Content: " << content << " | Cursor: " << cursorPosition << endl;
    }
    
    void setCursor(int pos) {
        cursorPosition = pos;
    }
    
    unique_ptr<EditorMemento> save() {
        cout << "Saving state..." << endl;
        return make_unique<EditorMemento>(content, cursorPosition);
    }
    
    void restore(const EditorMemento& memento) {
        content = memento.getContent();
        cursorPosition = memento.getCursorPosition();
        cout << "Restored state - Content: " << content 
             << " | Cursor: " << cursorPosition << endl;
    }
    
    void showContent() const {
        cout << "Current content: " << content << endl;
    }
};

// Caretaker
class History {
private:
    vector<unique_ptr<EditorMemento>> mementos;
    
public:
    void push(unique_ptr<EditorMemento> memento) {
        mementos.push_back(move(memento));
    }
    
    unique_ptr<EditorMemento> pop() {
        if (mementos.empty()) {
            return nullptr;
        }
        auto memento = move(mementos.back());
        mementos.pop_back();
        return memento;
    }
    
    bool isEmpty() const {
        return mementos.empty();
    }
};

int main() {
    cout << "=== Memento Pattern ===" << endl << endl;
    
    TextEditor editor;
    History history;
    
    editor.write("Hello");
    history.push(editor.save());
    
    editor.write(" World");
    history.push(editor.save());
    
    editor.write("!");
    history.push(editor.save());
    
    editor.write(" This is awesome.");
    
    cout << "\nUndo operations:" << endl;
    
    auto memento = history.pop();
    if (memento) editor.restore(*memento);
    
    memento = history.pop();
    if (memento) editor.restore(*memento);
    
    memento = history.pop();
    if (memento) editor.restore(*memento);
    
    return 0;
}
