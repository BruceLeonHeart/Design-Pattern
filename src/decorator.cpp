#include <iostream>
#include <string>
#include <memory>

/**
 * @brief 1. Component (组件接口)
 * 定义了通知器的统一接口。
 */
class INotifier {
public:
    virtual ~INotifier() = default;
    virtual void send(const std::string& message) = 0;
};

/**
 * @brief 2. ConcreteComponent (具体组件)
 * 这是基础的通知器，它只实现了最基本的功能（例如，通过邮件发送）。
 */
class Notifier : public INotifier {
public:
    void send(const std::string& message) override {
        std::cout << "Sending basic notification (e.g., email): '" << message << "'" << std::endl;
    }
};

/**
 * @brief 3. Decorator (装饰器基类)
 * 它遵循与组件相同的接口，并持有一个指向被包装组件的指针。
 * 它的 send 方法将工作委托给被包装的组件。
 */
class BaseDecorator : public INotifier {
protected:
    std::unique_ptr<INotifier> wrappedNotifier;

public:
    explicit BaseDecorator(std::unique_ptr<INotifier> notifier) : wrappedNotifier(std::move(notifier)) {}

    void send(const std::string& message) override {
        if (wrappedNotifier) {
            wrappedNotifier->send(message);
        }
    }
};

/**
 * @brief 4. ConcreteDecorator (具体装饰器)
 * 添加了发送 SMS 的功能。
 */
class SMSDecorator : public BaseDecorator {
public:
    explicit SMSDecorator(std::unique_ptr<INotifier> notifier) : BaseDecorator(std::move(notifier)) {}

    void send(const std::string& message) override {
        BaseDecorator::send(message); // 首先调用被包装对象的行为
        std::cout << "  -> Also sending SMS with message: '" << message << "'" << std::endl;
    }
};

/**
 * @brief 4. ConcreteDecorator (具体装饰器)
 * 添加了发送 Slack 消息的功能。
 */
class SlackDecorator : public BaseDecorator {
public:
    explicit SlackDecorator(std::unique_ptr<INotifier> notifier) : BaseDecorator(std::move(notifier)) {}

    void send(const std::string& message) override {
        BaseDecorator::send(message); // 首先调用被包装对象的行为
        std::cout << "  -> Also sending Slack message: '" << message << "'" << std::endl;
    }
};

// 5. Client (客户端)
int main() {
    // 1. 创建一个基础通知器
    auto notifier = std::make_unique<Notifier>();

    // 2. 动态地用装饰器包装它
    // 首先用 SMS 装饰器包装
    auto smsNotifier = std::make_unique<SMSDecorator>(std::move(notifier));
    // 然后用 Slack 装饰器包装已经包装过的通知器
    auto slackAndSmsNotifier = std::make_unique<SlackDecorator>(std::move(smsNotifier));

    std::cout << "--- Client: Sending notification with all decorators ---" << std::endl;
    slackAndSmsNotifier->send("System will restart in 5 minutes!");

    std::cout << "\n--- Client: Sending notification with only one decorator ---" << std::endl;
    auto simpleSmsNotifier = std::make_unique<SMSDecorator>(std::make_unique<Notifier>());
    simpleSmsNotifier->send("Hello world!");

    return 0;
}
