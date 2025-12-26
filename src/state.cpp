#include <iostream>
#include <string>
#include <memory>
#include <typeinfo>

class Document; // Forward declaration

/**
 * @brief 2. The State interface
 * Declares methods that all Concrete State should implement.
 * It also provides a backreference to the Context object.
 */
class IState {
protected:
    Document* document_;
public:
    virtual ~IState() = default;
    void setContext(Document* doc) {
        document_ = doc;
    }
    virtual void publish() = 0;
    virtual void review(bool approved) = 0;
    virtual std::string getName() const = 0;
};

/**
 * @brief 1. The Context
 * Defines the interface of interest to clients. It also maintains a
 * reference to an instance of a State subclass, which represents the current
 * state of the Context.
 */
class Document {
private:
    std::unique_ptr<IState> state_;
public:
    explicit Document(); // Must be defined after states are fully declared

    void transitionTo(std::unique_ptr<IState> state) {
        std::cout << "Context: Transitioning from '" << state_->getName() 
                  << "' to '" << state->getName() << "'." << std::endl;
        state_ = std::move(state);
        state_->setContext(this);
    }

    void requestPublication() {
        state_->publish();
    }

    void doReview(bool approved) {
        state_->review(approved);
    }
};

// --- 3. Concrete States ---
class DraftState : public IState {
public:
    void publish() override; // Implemented after Document is fully defined
    void review(bool approved) override {
        std::cout << "DraftState: Cannot review a document in draft state." << std::endl;
    }
    std::string getName() const override { return "Draft"; }
};

class ModerationState : public IState {
public:
    void publish() override {
        std::cout << "ModerationState: Already waiting for review. Cannot publish again." << std::endl;
    }
    void review(bool approved) override; // Implemented after Document is fully defined
    std::string getName() const override { return "Moderation"; }
};

class PublishedState : public IState {
public:
    void publish() override {
        std::cout << "PublishedState: Document is already published." << std::endl;
    }
    void review(bool approved) override {
        std::cout << "PublishedState: A published document cannot be reviewed again." << std::endl;
    }
    std::string getName() const override { return "Published"; }
};

// Now we can implement the methods that need the other state types
Document::Document() {
    state_ = std::make_unique<DraftState>();
    state_->setContext(this);
}

void DraftState::publish() {
    std::cout << "DraftState: Requesting review..." << std::endl;
    document_->transitionTo(std::make_unique<ModerationState>());
}

void ModerationState::review(bool approved) {
    if (approved) {
        std::cout << "ModerationState: Review approved. Publishing document." << std::endl;
        document_->transitionTo(std::make_unique<PublishedState>());
    } else {
        std::cout << "ModerationState: Review rejected. Returning to draft." << std::endl;
        document_->transitionTo(std::make_unique<DraftState>());
    }
}

// 4. Client
int main() {
    Document doc;
    std::cout << "--- Document created in Draft state ---" << std::endl;

    std::cout << "\nAction: Review (should fail)" << std::endl;
    doc.doReview(true);

    std::cout << "\nAction: Publish" << std::endl;
    doc.requestPublication();

    std::cout << "\nAction: Publish again (should fail)" << std::endl;
    doc.requestPublication();

    std::cout << "\nAction: Review (rejected)" << std::endl;
    doc.doReview(false);

    std::cout << "\nAction: Publish again" << std::endl;
    doc.requestPublication();

    std::cout << "\nAction: Review (approved)" << std::endl;
    doc.doReview(true);

    std::cout << "\nAction: Publish again (should fail)" << std::endl;
    doc.requestPublication();

    return 0;
}
