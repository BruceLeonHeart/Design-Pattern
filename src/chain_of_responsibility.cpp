#include <iostream>
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 1. Handler (处理器接口)
 * Declares a method for building the chain of handlers and a method for
 * executing a request.
 */
class IHandler {
public:
    virtual ~IHandler() = default;
    virtual IHandler* setNext(IHandler* handler) = 0;
    virtual std::string handle(const std::string& request) = 0;
};

/**
 * @brief 2. BaseHandler (可选的抽象基类)
 * Provides default chaining behavior.
 */
class AbstractHandler : public IHandler {
private:
    IHandler* next_handler_ = nullptr;

public:
    IHandler* setNext(IHandler* handler) override {
        this->next_handler_ = handler;
        // Return a handler from here will let us link handlers in a convenient way
        // like this: handler1->setNext(handler2)->setNext(handler3);
        return handler;
    }

    std::string handle(const std::string& request) override {
        if (this->next_handler_) {
            return this->next_handler_->handle(request);
        }
        return "Request unhandled."; // Default response if chain ends
    }
};

/**
 * @brief 3. ConcreteHandlers
 */
class AuthenticationHandler : public AbstractHandler {
public:
    std::string handle(const std::string& request) override {
        if (request == "auth_fail") {
            return "AuthenticationHandler: Failed! Stopping chain.";
        }
        std::cout << "AuthenticationHandler: Passed." << std::endl;
        return AbstractHandler::handle(request); // Pass to the next
    }
};

class AuthorizationHandler : public AbstractHandler {
public:
    std::string handle(const std::string& request) override {
        if (request == "authz_fail") {
            return "AuthorizationHandler: User not authorized! Stopping chain.";
        }
        std::cout << "AuthorizationHandler: Passed." << std::endl;
        return AbstractHandler::handle(request); // Pass to the next
    }
};

class FinalProcessingHandler : public AbstractHandler {
public:
    std::string handle(const std::string& request) override {
        std::cout << "FinalProcessingHandler: Processing the request." << std::endl;
        return "Success: Request '" + request + "' was processed.";
    }
};

// 4. Client
int main() {
    AuthenticationHandler auth;
    AuthorizationHandler authz;
    FinalProcessingHandler final;

    // Build the chain
    auth.setNext(&authz)->setNext(&final);

    std::cout << "--- Sending a valid request ---" << std::endl;
    std::cout << "Client: " << auth.handle("valid_request") << "\n" << std::endl;

    std::cout << "--- Sending a request that fails authentication ---" << std::endl;
    std::cout << "Client: " << auth.handle("auth_fail") << "\n" << std::endl;

    std::cout << "--- Sending a request that fails authorization ---" << std::endl;
    std::cout << "Client: " << auth.handle("authz_fail") << "\n" << std::endl;

    return 0;
}
