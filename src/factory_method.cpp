#include <iostream>
#include <string>
#include <memory>

// --- 1. Product Interface ---
class ITransport {
public:
    virtual ~ITransport() = default;
    virtual void deliver() = 0;
};

// --- 2. ConcreteProduct Implementations ---
class Truck : public ITransport {
public:
    void deliver() override {
        std::cout << "Delivering by land in a box truck." << std::endl;
    }
};

class Ship : public ITransport {
public:
    void deliver() override {
        std::cout << "Delivering by sea in a container ship." << std::endl;
    }
};

// --- 3. Creator Class ---
// The Creator class declares the factory method that is supposed to return an
// object of a Product class. The Creator's subclasses usually provide the
// implementation of this method.
class Logistics {
public:
    virtual ~Logistics() = default;

    // The factory method
    virtual std::unique_ptr<ITransport> createTransport() = 0;

    // The Creator's primary responsibility is not creating products. It usually
    // contains some core business logic that relies on Product objects, returned
    // by the factory method.
    void planDelivery() {
        std::cout << "Logistics: Planning delivery..." << std::endl;
        std::unique_ptr<ITransport> transport = createTransport();
        transport->deliver();
    }
};

// --- 4. ConcreteCreator Implementations ---
// They override the factory method in order to change the resulting product's type.
class RoadLogistics : public Logistics {
public:
    std::unique_ptr<ITransport> createTransport() override {
        return std::make_unique<Truck>();
    }
};

class SeaLogistics : public Logistics {
public:
    std::unique_ptr<ITransport> createTransport() override {
        return std::make_unique<Ship>();
    }
};

// --- 5. Client ---
int main() {
    std::cout << "Client: I'm not aware of the creator's class, but it still works.\n" << std::endl;

    std::unique_ptr<Logistics> roadLogistics = std::make_unique<RoadLogistics>();
    roadLogistics->planDelivery();

    std::cout << std::endl;

    std::unique_ptr<Logistics> seaLogistics = std::make_unique<SeaLogistics>();
    seaLogistics->planDelivery();

    return 0;
}
