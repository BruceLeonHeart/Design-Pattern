#include <iostream>
#include <vector>
#include <iterator> // For std::iterator

/**
 * @brief 1. ConcreteAggregate
 * This is our custom collection class.
 */
class NumberCollection {
private:
    std::vector<int> numbers_;

public:
    // The custom iterator class is often defined inside the collection class.
    /**
     * @brief 2. ConcreteIterator
     */
    class Iterator : public std::iterator<std::input_iterator_tag, int> {
    private:
        int* ptr_;
    public:
        explicit Iterator(int* ptr) : ptr_(ptr) {}

        // Overload operators to behave like a standard iterator
        Iterator& operator++() { ++ptr_; return *this; } // Pre-increment
        bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }
        int& operator*() const { return *ptr_; }
    };

    void add(int number) {
        numbers_.push_back(number);
    }

    // 3. Aggregate interface methods
    // These methods allow the collection to be used in range-based for loops.
    Iterator begin() {
        return Iterator(&numbers_[0]);
    }

    Iterator end() {
        return Iterator(&numbers_[0] + numbers_.size());
    }
};

/**
 * @brief 4. Client
 * The client uses the iterator to traverse the collection without knowing its
 * internal structure (std::vector).
 */
int main() {
    NumberCollection collection;
    collection.add(10);
    collection.add(20);
    collection.add(30);
    collection.add(40);

    std::cout << "--- Using range-based for loop (thanks to Iterator pattern) ---" << std::endl;
    for (int number : collection) {
        std::cout << "Number: " << number << std::endl;
    }

    std::cout << "\n--- Using traditional iterator loop ---" << std::endl;
    for (auto it = collection.begin(); it != collection.end(); ++it) {
        std::cout << "Number from iterator: " << *it << std::endl;
    }

    return 0;
}
