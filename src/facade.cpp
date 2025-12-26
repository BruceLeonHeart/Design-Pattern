#include <iostream>
#include <string>
#include <memory>

// --- 1. Subsystem Classes ---
// 这些是复杂子系统的组成部分。客户端通常不希望直接与它们打交道。

class CPU {
public:
    void freeze() { std::cout << "CPU: Freezing..." << std::endl; }
    void jump(long position) { std::cout << "CPU: Jumping to boot address " << position << std::endl; }
    void execute() { std::cout << "CPU: Executing..." << std::endl; }
};

class Memory {
public:
    void load(long position, const std::string& data) {
        std::cout << "Memory: Loading data '" << data << "' to position " << position << std::endl;
    }
};

class HardDrive {
public:
    std::string read(long lba, int size) {
        std::cout << "HardDrive: Reading " << size << " bytes from LBA " << lba << std::endl;
        return "BOOT_SECTOR_DATA";
    }
};

// --- 2. Facade Class ---
// 为复杂的子系统提供一个简单的、统一的接口。

class ComputerFacade {
private:
    std::unique_ptr<CPU> processor;
    std::unique_ptr<Memory> ram;
    std::unique_ptr<HardDrive> hdd;

public:
    ComputerFacade() :
        processor(std::make_unique<CPU>()),
        ram(std::make_unique<Memory>()),
        hdd(std::make_unique<HardDrive>()) {}

    void start() {
        std::cout << "--- ComputerFacade: Starting computer ---" << std::endl;
        processor->freeze();
        ram->load(0, hdd->read(0, 1024));
        processor->jump(0);
        processor->execute();
        std::cout << "--- ComputerFacade: Computer started successfully! ---" << std::endl;
    }
};

// --- 3. Client ---
// 客户端通过简单的外观接口与系统交互。
int main() {
    ComputerFacade computer;
    computer.start();
    return 0;
}
