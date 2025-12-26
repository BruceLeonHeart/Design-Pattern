#include <iostream>
#include <string>
#include <memory>
#include <vector>

class Editor; // Forward declaration

/**
 * @brief 2. The Memento
 * Stores the internal state of the Originator. It should be opaque to the Caretaker.
 */
class EditorMemento {
private:
    // Only the Originator (Editor) can access the memento's state.
    friend class Editor;

    std::string state_;

    explicit EditorMemento(std::string state) : state_(std::move(state)) {}

    std::string getState() const {
        return state_;
    }
};

/**
 * @brief 1. The Originator
 * Creates a memento containing a snapshot of its current internal state.
 * Uses the memento to restore its internal state.
 */
class Editor {
private:
    std::string text_;

public:
    void type(const std::string& words) {
        text_ += words;
    }

    std::string getText() const {
        return text_;
    }

    // Creates a memento to save the current state.
    std::unique_ptr<EditorMemento> createMemento() const {
        // The constructor of EditorMemento is private.
        // std::make_unique is a global function and not a friend of EditorMemento, so it cannot call the private constructor.
        // However, 'new' is called within the context of Editor's member function, which IS a friend.
        return std::unique_ptr<EditorMemento>(new EditorMemento(text_));
    }

    // Restores the state from a memento object.
    void restore(const EditorMemento& memento) {
        text_ = memento.getState();
    }
};

/**
 * @brief 3. The Caretaker
 * Is responsible for the memento's safekeeping but never operates on or
 * examines its contents.
 */
class History {
private:
    Editor& editor_;
    std::vector<std::unique_ptr<EditorMemento>> mementos_;

public:
    explicit History(Editor& editor) : editor_(editor) {}

    void save() {
        std::cout << "History: Saving editor's state..." << std::endl;
        mementos_.push_back(editor_.createMemento());
    }

    void undo() {
        if (mementos_.empty()) {
            std::cout << "History: No states to undo." << std::endl;
            return;
        }
        std::unique_ptr<EditorMemento> memento = std::move(mementos_.back());
        mementos_.pop_back();
        std::cout << "History: Restoring state..." << std::endl;
        editor_.restore(*memento);
    }
};

// 4. Client
int main() {
    Editor editor;
    History history(editor);

    editor.type("This is the first sentence.");
    history.save();

    editor.type(" This is the second.");
    history.save();

    editor.type(" And this is the third.");
    std::cout << "Current Text: " << editor.getText() << std::endl;

    std::cout << "\n--- Undoing ---" << std::endl;
    history.undo();
    std::cout << "After first undo: " << editor.getText() << std::endl;

    history.undo();
    std::cout << "After second undo: " << editor.getText() << std::endl;

    return 0;
}
