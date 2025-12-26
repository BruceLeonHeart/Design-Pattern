#include <iostream>
#include <string>
#include <memory>

class BaseComponent; // Forward declaration

/**
 * @brief 1. The Mediator interface
 * Declares a method used by components to notify the mediator about various events.
 */
class IMediator {
public:
    virtual ~IMediator() = default;
    virtual void notify(BaseComponent* sender, const std::string& event) = 0;
};

/**
 * @brief 3. The base Component class
 * Provides basic functionality of storing a mediator's instance.
 */
class BaseComponent {
protected:
    IMediator* mediator_;
public:
    explicit BaseComponent(IMediator* mediator = nullptr) : mediator_(mediator) {}
    void setMediator(IMediator* mediator) {
        mediator_ = mediator;
    }
};

/**
 * @brief 4. Concrete Colleagues (Components)
 * They don't know about each other. They only communicate with the mediator.
 */
class LoginButton : public BaseComponent {
public:
    void click() {
        std::cout << "LoginButton: Clicked." << std::endl;
        if (mediator_) {
            mediator_->notify(this, "click");
        }
    }
};

class UsernameTextBox : public BaseComponent {
private:
    std::string username_;
public:
    void setText(const std::string& username) {
        std::cout << "UsernameTextBox: Text changed to '" << username << "'." << std::endl;
        username_ = username;
        if (mediator_) {
            mediator_->notify(this, "textChanged");
        }
    }
    std::string getText() const { return username_; }
};

/**
 * @brief 2. Concrete Mediator
 * Implements cooperative behavior by coordinating several components.
 */
class AuthenticationDialog : public IMediator {
private:
    UsernameTextBox* username_box_;
    LoginButton* login_button_;

public:
    void setComponents(UsernameTextBox* user, LoginButton* login) {
        username_box_ = user;
        username_box_->setMediator(this);
        login_button_ = login;
        login_button_->setMediator(this);
    }

    void notify(BaseComponent* sender, const std::string& event) override {
        if (sender == login_button_ && event == "click") {
            std::cout << "Mediator: Login button clicked. Authenticating user '" << username_box_->getText() << "'..." << std::endl;
            // ... authentication logic ...
        }
    }
};

// 5. Client
int main() {
    UsernameTextBox username_box;
    LoginButton login_button;
    AuthenticationDialog dialog;

    dialog.setComponents(&username_box, &login_button);

    std::cout << "--- Client triggers actions ---" << std::endl;
    username_box.setText("test_user");
    login_button.click();

    return 0;
}
