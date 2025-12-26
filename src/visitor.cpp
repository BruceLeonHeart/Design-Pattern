#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Forward declarations to resolve circular dependencies
class Wheel;
class Engine;
class Body;
class Car;

/**
 * @brief 1. The Visitor Interface
 * Declares a set of visiting methods that correspond to element classes.
 */
class IVisitor {
public:
    virtual ~IVisitor() = default;
    virtual void visit(Wheel& wheel) = 0;
    virtual void visit(Engine& engine) = 0;
    virtual void visit(Body& body) = 0;
    virtual void visit(Car& car) = 0;
};

/**
 * @brief 2. The Element Interface
 * Declares a method for "accepting" a visitor.
 */
class ICarElement {
public:
    virtual ~ICarElement() = default;
    virtual void accept(IVisitor& visitor) = 0;
};

// --- 3. Concrete Elements ---
class Wheel : public ICarElement {
private:
    std::string name_;
public:
    explicit Wheel(const std::string& name) : name_(name) {}
    std::string getName() const { return name_; }
    void accept(IVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class Engine : public ICarElement {
public:
    void accept(IVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class Body : public ICarElement {
public:
    void accept(IVisitor& visitor) override {
        visitor.visit(*this);
    }
};

// This is also a ConcreteElement, and an ObjectStructure (Composite)
class Car : public ICarElement {
private:
    std::vector<std::unique_ptr<ICarElement>> elements_;
public:
    Car() {
        elements_.push_back(std::make_unique<Wheel>("front left"));
        elements_.push_back(std::make_unique<Wheel>("front right"));
        elements_.push_back(std::make_unique<Wheel>("back left"));
        elements_.push_back(std::make_unique<Wheel>("back right"));
        elements_.push_back(std::make_unique<Body>());
        elements_.push_back(std::make_unique<Engine>());
    }
    void accept(IVisitor& visitor) override {
        for (auto& elem : elements_) {
            elem->accept(visitor);
        }
        visitor.visit(*this); // Visit the car itself
    }
};

// --- 4. Concrete Visitors ---
class PrintVisitor : public IVisitor {
public:
    void visit(Wheel& wheel) override { std::cout << "Visiting " << wheel.getName() << " wheel." << std::endl; }
    void visit(Engine& engine) override { std::cout << "Visiting engine." << std::endl; }
    void visit(Body& body) override { std::cout << "Visiting body." << std::endl; }
    void visit(Car& car) override { std::cout << "Visiting car." << std::endl; }
};

class DoActionVisitor : public IVisitor {
public:
    void visit(Wheel& wheel) override { std::cout << "Pumping " << wheel.getName() << " wheel." << std::endl; }
    void visit(Engine& engine) override { std::cout << "Starting engine." << std::endl; }
    void visit(Body& body) override { std::cout << "Washing body." << std::endl; }
    void visit(Car& car) override { std::cout << "Performing overall car check." << std::endl; }
};

// --- 5. Client ---
int main() {
    Car car;

    std::cout << "--- Using PrintVisitor ---" << std::endl;
    PrintVisitor print_visitor;
    car.accept(print_visitor);

    std::cout << "\n--- Using DoActionVisitor ---" << std::endl;
    DoActionVisitor do_action_visitor;
    car.accept(do_action_visitor);

    return 0;
}
