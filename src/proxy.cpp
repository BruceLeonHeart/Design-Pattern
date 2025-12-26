#include <iostream>
#include <string>
#include <memory>
#include <chrono>
#include <thread>

/**
 * @brief 1. Subject (主题接口)
 * 定义了 RealSubject 和 Proxy 的共同接口，使得客户端可以统一处理它们。
 */
class Image {
public:
    virtual ~Image() = default;
    virtual void display() = 0;
};

/**
 * @brief 2. RealSubject (真实主题)
 * 定义了 Proxy 所代表的真实对象。
 * 这是一个开销很大的对象，构造函数模拟了从磁盘加载图片的耗时操作。
 */
class RealImage : public Image {
private:
    std::string filename;

public:
    explicit RealImage(const std::string& filename) : filename(filename) {
        // 模拟从磁盘加载图片的耗时操作
        std::cout << "Loading image from " << filename << "..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout << "Image loaded: " << filename << std::endl;
    }

    void display() override {
        std::cout << "Displaying " << filename << std::endl;
    }
};

/**
 * @brief 3. Proxy (代理)
 * 控制对 RealSubject 的访问，并负责在需要时创建它（懒加载）。
 */
class ProxyImage : public Image {
private:
    /*
        如果考虑这里换成持有Image的指针/引用？ （依赖倒置原则）
        必要性不大：
        1.[创建责任]由于代理类（ProxyImage）承担了管理真实服务类（RealImage）生命周期的职责（特别是在需要时创建它），
        所以它无法与 RealImage 的具体实现完全解耦。这是一个在软件设计中非常经典的权衡（Trade-off）。
        我们为了获得“延迟加载”这个好处，让代理类承担了创建对象的责任，
        而这个责任不可避免地引入了对具体类的依赖。因此，在这种场景下，
        将成员变量从 std::unique_ptr<RealImage> 修改为 std::unique_ptr<Image> 
        只是一个小的改进，它将依赖限制在了最小的范围内（仅创建对象的那一行），
        但并没有、也无法消除这个依赖本身。

        2.[访问扩展功能] RealImage 除了实现 Image 接口的 display() 方法外，
        可能还有一些自己独有的、不适合放入公共接口 Image 的方法, 而暴露给客户端只有最初的接口方法。

        3.[性能微优化] （有些牵强QAQ）这是一个非常罕见且通常不推荐的理由。
        如果代理需要频繁地、在性能极度敏感的循环中调用真实对象的方法，
        直接持有具体类的指针可能会允许编译器进行去虚拟化（devirtualization），
        从而将动态派发的虚函数调用优化为静态的直接函数调用，省去虚函数表的查找开销。

        但这通常是过度设计的，除非性能分析明确指出虚函数调用是瓶颈，否则不应为此牺牲设计的灵活性。




    */
    std::unique_ptr<RealImage> realImage; // 使用智能指针管理 RealImage 的生命周期
    std::string filename;

public:
    explicit ProxyImage(const std::string& filename) : filename(filename), realImage(nullptr) {
        std::cout << "ProxyImage created for " << filename << ". Real image is not loaded yet." << std::endl;
    }

    void display() override {
        // 这是代理模式的核心。代理对象控制着对真实对象的访问。
        // 在这个“虚拟代理”的例子中，控制逻辑是“懒加载” (Lazy Initialization)。
        // 只有在第一次调用 display() 时，才真正创建和加载 RealImage 对象。
        if (realImage == nullptr) {
            std::cout << "Proxy: RealImage needs to be loaded." << std::endl;
            realImage = std::make_unique<RealImage>(filename);
        }
        // 在完成自己的职责后（比如懒加载、权限检查、日志记录等），
        // 代理将请求“转发”或“委托”给真实的服务对象去执行。
        realImage->display();
    }
};

// 4. Client (客户端)
void clientCall()
{
    std::cout << "--- Client: Creating proxy to access the image. ---" << std::endl;
    std::unique_ptr<Image> image = std::make_unique<ProxyImage>("photo.jpg");
    
    std::cout << "\n--- Client: Proxy is created. Now calling display() for the first time. ---" << std::endl;
    image->display(); // 第一次调用，会触发 RealImage 的加载

    std::cout << "\n--- Client: Calling display() for the second time. ---" << std::endl;
    image->display(); // 第二次调用，直接使用已加载的 RealImage，不会再次加载

}

int main() {
    clientCall();
    return 0;
}