#include <iostream>
#include <string>
#include <memory>
#include <stack>

// --- 2. Receiver ---
// Knows how to perform the actual operations.
class TextEditor {
private:
    std::string text_;
    std::string clipboard_;
public:
    void type(const std::string& words) {
        text_ += words;
        std::cout << "Editor: Current text is '" << text_ << "'" << std::endl;
    }
    void copy() {
        clipboard_ = text_; // Simplified: copy all text
        std::cout << "Editor: Copied '" << text_ << "' to clipboard." << std::endl;
    }
    void paste() {
        text_ += clipboard_;
        std::cout << "Editor: Pasted from clipboard. Current text is '" << text_ << "'" << std::endl;
    }
    std::string getText() const { return text_; }
    void setText(const std::string& text) { text_ = text; }
};

// --- 1. Command Interface ---
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
protected:
    TextEditor& editor_;
    explicit ICommand(TextEditor& editor) : editor_(editor) {}
};

// --- 3. ConcreteCommands ---
class TypeCommand : public ICommand {
private:
    std::string to_add_;
    std::string text_before_;
public:
    TypeCommand(TextEditor& editor, const std::string& to_add) : ICommand(editor), to_add_(to_add) {}

    void execute() override {
        text_before_ = editor_.getText();
        editor_.type(to_add_);
    }
    void undo() override {
        editor_.setText(text_before_);
        std::cout << "Undo: Reverted typing. Text is now '" << editor_.getText() << "'" << std::endl;
    }
};

class PasteCommand : public ICommand {
private:
    std::string text_before_;
public:
    explicit PasteCommand(TextEditor& editor) : ICommand(editor) {}

    void execute() override {
        text_before_ = editor_.getText();
        editor_.paste();
    }
    void undo() override {
        editor_.setText(text_before_);
        std::cout << "Undo: Reverted paste. Text is now '" << editor_.getText() << "'" << std::endl;
    }
};

// --- 4. Invoker ---
// Asks the command to carry out the request and holds the history for undo.
class CommandHistory {
private:
    std::stack<std::unique_ptr<ICommand>> history_;
public:
    void executeAndStore(std::unique_ptr<ICommand> cmd) {
        cmd->execute();
        history_.push(std::move(cmd));
    }
    void undoLast() {
        if (!history_.empty()) {
            history_.top()->undo();
            history_.pop();
        } else {
            std::cout << "History is empty. Nothing to undo." << std::endl;
        }
    }
};

// --- 5. Client ---
int main() {
    TextEditor editor;
    CommandHistory history;

    std::cout << "--- Executing commands ---" << std::endl;
    history.executeAndStore(std::make_unique<TypeCommand>(editor, "Hello "));
    history.executeAndStore(std::make_unique<TypeCommand>(editor, "World!"));
    
    editor.copy(); // This is a direct action, not a command in this simple example

    history.executeAndStore(std::make_unique<PasteCommand>(editor));

    std::cout << "\n--- Undoing commands ---" << std::endl;
    history.undoLast(); // Undo paste
    history.undoLast(); // Undo "World!"
    history.undoLast(); // Undo "Hello "
    history.undoLast(); // Try to undo on empty history

    return 0;
}
