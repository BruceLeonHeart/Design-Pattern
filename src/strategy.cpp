#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>

/**
 * @brief 1. The Strategy interface
 * Declares operations common to all supported versions of some algorithm.
 */
class ISortStrategy {
public:
    virtual ~ISortStrategy() = default;
    virtual void sort(std::vector<int>& data) const = 0;
};

/**
 * @brief 2. Concrete Strategies
 * Implement the algorithm while following the base Strategy interface.
 */
class BubbleSortStrategy : public ISortStrategy {
public:
    void sort(std::vector<int>& data) const override {
        std::cout << "Sorting using Bubble Sort." << std::endl;
        // A simple (and inefficient) bubble sort for demonstration.
        int n = data.size();
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    std::swap(data[j], data[j + 1]);
                }
            }
        }
    }
};

class QuickSortStrategy : public ISortStrategy {
public:
    void sort(std::vector<int>& data) const override {
        std::cout << "Sorting using Quick Sort (std::sort)." << std::endl;
        std::sort(data.begin(), data.end());
    }
};

/**
 * @brief 3. The Context
 * Defines the interface of interest to clients. It maintains a reference to one
 * of the strategy objects.
 */
class SortContext {
private:
    std::unique_ptr<ISortStrategy> strategy_;
    std::vector<int> data_;

public:
    explicit SortContext(std::vector<int> data) : data_(std::move(data)) {}

    void setStrategy(std::unique_ptr<ISortStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    void performSort() {
        if (strategy_) {
            strategy_->sort(data_);
            std::cout << "Sorted data: ";
            for (int i : data_) {
                std::cout << i << " ";
            }
            std::cout << std::endl;
        } else {
            std::cout << "No sort strategy set." << std::endl;
        }
    }
};

// 4. Client
int main() {
    SortContext context({5, 1, 4, 2, 8});

    std::cout << "--- Client: Setting BubbleSort strategy ---" << std::endl;
    context.setStrategy(std::make_unique<BubbleSortStrategy>());
    context.performSort();

    std::cout << "\n--- Client: Setting QuickSort strategy ---" << std::endl;
    // Reset data for a fair comparison
    SortContext context2({5, 1, 4, 2, 8});
    context2.setStrategy(std::make_unique<QuickSortStrategy>());
    context2.performSort();

    return 0;
}
