#include <iostream>
#include <string>
#include <vector>

/**
 * @brief 1. The AbstractClass
 * Defines the algorithm's skeleton and declares abstract primitive operations
 * and optional hook operations.
 */
class DataProcessor {
public:
    // The template method defines the skeleton of an algorithm.
    // It's often non-virtual to prevent subclasses from changing the algorithm's structure.
    void process() const {
        loadData();
        parseData();
        analyzeData();
        saveReport();
        hook_sendNotification(); // Optional hook
    }

    virtual ~DataProcessor() = default;

protected:
    // Primitive operations to be implemented by subclasses
    virtual void loadData() const = 0;
    virtual void parseData() const = 0;
    virtual void saveReport() const = 0;

    // A concrete operation common to all subclasses
    void analyzeData() const {
        std::cout << "  - Analyzing data (common step)..." << std::endl;
    }

    // A "hook" operation. Subclasses are free to override it, but it's not mandatory.
    virtual void hook_sendNotification() const {}
};

/**
 * @brief 2. ConcreteClasses
 * Implement the primitive operations.
 */
class CSVDataProcessor : public DataProcessor {
protected:
    void loadData() const override {
        std::cout << "CSVProcessor: Loading data from a CSV file." << std::endl;
    }
    void parseData() const override {
        std::cout << "CSVProcessor: Parsing comma-separated values." << std::endl;
    }
    void saveReport() const override {
        std::cout << "CSVProcessor: Saving report to a CSV file." << std::endl;
    }
};

class JSONDataProcessor : public DataProcessor {
protected:
    void loadData() const override {
        std::cout << "JSONProcessor: Loading data from a JSON file." << std::endl;
    }
    void parseData() const override {
        std::cout << "JSONProcessor: Parsing JSON data." << std::endl;
    }
    void saveReport() const override {
        std::cout << "JSONProcessor: Saving report to a JSON file." << std::endl;
    }
    // Overriding the hook
    void hook_sendNotification() const override {
        std::cout << "  - JSONProcessor: Sending email notification." << std::endl;
    }
};

// 3. Client
void clientCode(const DataProcessor& processor) {
    processor.process();
}

int main() {
    std::cout << "--- Client: Using CSVDataProcessor ---" << std::endl;
    CSVDataProcessor csvProcessor;
    clientCode(csvProcessor);

    std::cout << "\n--- Client: Using JSONDataProcessor ---" << std::endl;
    JSONDataProcessor jsonProcessor;
    clientCode(jsonProcessor);

    return 0;
}
