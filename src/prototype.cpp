#include <iostream>
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 1. The Prototype Interface
 * Declares the cloning method.
 */
class IPrototype {
public:
    virtual ~IPrototype() = default;
    virtual std::unique_ptr<IPrototype> clone() const = 0;
    virtual void show() const = 0;
    virtual void setOwner(const std::string& owner) = 0;
};

/**
 * @brief 2. A ConcretePrototype
 * Implements the cloning method.
 */
class Sheep : public IPrototype {
private:
    std::string name_;
    std::string category_;
    std::string owner_;

public:
    Sheep(const std::string& name, const std::string& category)
        : name_(name), category_(category) {}

    // The cloning method, implemented via the copy constructor.
    std::unique_ptr<IPrototype> clone() const override {
        return std::make_unique<Sheep>(*this);
    }

    void show() const override {
        std::cout << "Sheep [Name: " << name_ << ", Category: " << category_
                  << ", Owner: " << owner_ << "]" << std::endl;
    }

    void setOwner(const std::string& owner) override {
        owner_ = owner;
    }
};

/**
 * @brief 3. Client
 * The client can produce a copy of any object that follows the prototype interface.
 */
int main() {
    // Create a prototype object. This could be a complex, pre-configured object.
    auto dolly = std::make_unique<Sheep>("Dolly", "Mountain Sheep");
    dolly->setOwner("Dr. Ian Wilmut");

    std::cout << "--- Original Prototype ---" << std::endl;
    dolly->show();

    // Now, clone it to create new objects.
    std::cout << "\n--- Cloned Objects ---" << std::endl;

    // Clone 1
    auto dolly_clone1 = dolly->clone();
    dolly_clone1->setOwner("Scottish Farm");
    dolly_clone1->show();

    // Clone 2
    auto dolly_clone2 = dolly->clone();
    dolly_clone2->setOwner("Another Farm");
    dolly_clone2->show();

    std::cout << "\n--- Original is unchanged ---" << std::endl;
    dolly->show();

    return 0;
}
