#include <iostream>
#include <string>
#include <memory>

// --- 1. AbstractProduct Interfaces ---

class IButton {
public:
    virtual ~IButton() = default;
    virtual void paint() = 0;
};

class ICheckbox {
public:
    virtual ~ICheckbox() = default;
    virtual void paint() = 0;
};

// --- 2. ConcreteProduct Implementations ---

// Windows Product Family
class WindowsButton : public IButton {
public:
    void paint() override { std::cout << "Painting a Windows-style button." << std::endl; }
};

class WindowsCheckbox : public ICheckbox {
public:
    void paint() override { std::cout << "Painting a Windows-style checkbox." << std::endl; }
};

// MacOS Product Family
class MacOSButton : public IButton {
public:
    void paint() override { std::cout << "Painting a MacOS-style button." << std::endl; }
};

class MacOSCheckbox : public ICheckbox {
public:
    void paint() override { std::cout << "Painting a MacOS-style checkbox." << std::endl; }
};

// --- 3. AbstractFactory Interface ---

class IGUIFactory {
public:
    virtual ~IGUIFactory() = default;
    virtual std::unique_ptr<IButton> createButton() = 0;
    virtual std::unique_ptr<ICheckbox> createCheckbox() = 0;
};

// --- 4. ConcreteFactory Implementations ---

class WindowsFactory : public IGUIFactory {
public:
    std::unique_ptr<IButton> createButton() override { return std::make_unique<WindowsButton>(); }
    std::unique_ptr<ICheckbox> createCheckbox() override { return std::make_unique<WindowsCheckbox>(); }
};

class MacOSFactory : public IGUIFactory {
public:
    std::unique_ptr<IButton> createButton() override { return std::make_unique<MacOSButton>(); }
    std::unique_ptr<ICheckbox> createCheckbox() override { return std::make_unique<MacOSCheckbox>(); }
};

// --- 5. Client ---
// The client code works with factories and products only through abstract types:
// IGUIFactory, IButton, and ICheckbox.
class Application {
private:
    std::unique_ptr<IButton> button;
    std::unique_ptr<ICheckbox> checkbox;

public:
    explicit Application(IGUIFactory& factory) {
        button = factory.createButton();
        checkbox = factory.createCheckbox();
    }
    void paintUI() {
        button->paint();
        checkbox->paint();
    }
};

int main() {
    // The application can be configured with any factory at runtime.
    std::cout << "Client: Configuring application with WindowsFactory." << std::endl;
    WindowsFactory winFactory;
    Application app1(winFactory);
    app1.paintUI();

    std::cout << "\nClient: Configuring application with MacOSFactory." << std::endl;
    MacOSFactory macFactory;
    Application app2(macFactory);
    app2.paintUI();

    return 0;
}
