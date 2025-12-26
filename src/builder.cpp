#include <iostream>
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 1. The Product
 * The complex object we want to build.
 */
class Computer {
public:
    void addPart(const std::string& part) {
        parts_.push_back(part);
    }

    void show() const {
        std::cout << "Computer Parts: ";
        for (const auto& part : parts_) {
            if (part == parts_.back()) {
                std::cout << part;
            } else {
                std::cout << part << ", ";
            }
        }
        std::cout << std::endl;
    }

private:
    std::vector<std::string> parts_;
};

/**
 * @brief 2. The Builder Interface
 * Specifies methods for creating the different parts of the Product.
 */
class IComputerBuilder {
public:
    virtual ~IComputerBuilder() = default;
    virtual void buildCPU() = 0;
    virtual void buildRAM() = 0;
    virtual void buildStorage() = 0;
    virtual void buildGPU() = 0;
    virtual std::unique_ptr<Computer> getComputer() = 0;
};

/**
 * @brief 3. ConcreteBuilder
 * Implements the building steps for a specific representation.
 */
class GamingComputerBuilder : public IComputerBuilder {
private:
    std::unique_ptr<Computer> computer_;

public:
    GamingComputerBuilder() { computer_ = std::make_unique<Computer>(); }

    void buildCPU() override { computer_->addPart("High-end CPU"); }
    void buildRAM() override { computer_->addPart("32GB RAM"); }
    void buildStorage() override { computer_->addPart("1TB NVMe SSD"); }
    void buildGPU() override { computer_->addPart("NVIDIA RTX 4090"); }

    std::unique_ptr<Computer> getComputer() override {
        return std::move(computer_);
    }
};

class OfficeComputerBuilder : public IComputerBuilder {
private:
    std::unique_ptr<Computer> computer_;

public:
    OfficeComputerBuilder() { computer_ = std::make_unique<Computer>(); }

    void buildCPU() override { computer_->addPart("Mid-range CPU"); }
    void buildRAM() override { computer_->addPart("16GB RAM"); }
    void buildStorage() override { computer_->addPart("512GB SATA SSD"); }
    void buildGPU() override { computer_->addPart("Integrated GPU"); }

    std::unique_ptr<Computer> getComputer() override {
        return std::move(computer_);
    }
};

/**
 * @brief 4. The Director (Optional)
 * Defines the order in which to execute building steps.
 */
class ComputerAssembler {
public:
    void assemble(IComputerBuilder& builder) {
        builder.buildCPU();
        builder.buildRAM();
        builder.buildStorage();
        builder.buildGPU();
    }
};

// 5. Client
int main() {
    ComputerAssembler assembler;

    std::cout << "--- Building a Gaming Computer ---" << std::endl;
    GamingComputerBuilder gamingBuilder;
    assembler.assemble(gamingBuilder);
    std::unique_ptr<Computer> gamingComputer = gamingBuilder.getComputer();
    gamingComputer->show();

    std::cout << "\n--- Building an Office Computer ---" << std::endl;
    OfficeComputerBuilder officeBuilder;
    assembler.assemble(officeBuilder);
    std::unique_ptr<Computer> officeComputer = officeBuilder.getComputer();
    officeComputer->show();

    return 0;
}
