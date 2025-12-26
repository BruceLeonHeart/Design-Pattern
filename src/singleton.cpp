#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <vector>

/**
 * @brief The Singleton class defines the `getInstance` method that serves as an
 * alternative to constructor and lets clients access the same instance of this
 * class over and over.
 *
 * This is a thread-safe implementation using a local static variable (Meyers' Singleton).
 */
class Logger {
public:
    // 1. Delete copy constructor and copy assignment operator to prevent cloning.
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // 2. The public static method to get the single instance.
    static Logger& getInstance() {
        // C++11 guarantees that the initialization of local static variables
        // is thread-safe. This is the "Meyers' Singleton".
        static Logger instance;
        return instance;
    }

    void log(const std::string& message) {
        std::cout << "[LOG]: " << message << std::endl;
    }

private:
    // 3. The constructor is private to prevent direct instantiation.
    Logger() {
        std::cout << "Logger instance created." << std::endl;
    }
};

void thread_task(const std::string& thread_name) {
    // All threads will access the very same Logger instance.
    Logger& logger = Logger::getInstance();
    logger.log("Message from " + thread_name);
}

int main() {
    std::cout << "--- Singleton Pattern Demo ---" << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(thread_task, "Thread " + std::to_string(i + 1));
    }

    for (auto& t : threads) {
        t.join();
    }

    return 0;
}
