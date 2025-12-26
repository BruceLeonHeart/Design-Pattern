#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

/**
 * @brief 1. Component (组件接口)
 * 定义了叶子节点和组合节点的共同接口。
 * 客户端可以通过这个接口统一地处理树中的所有对象。
 */
class IFileSystemNode {
public:
    virtual ~IFileSystemNode() = default;
    virtual void ls(int indent = 0) const = 0; // list an show content
    virtual std::string getName() const = 0;

    // 管理子节点的方法。叶子节点通常不支持这些。
    virtual void add(std::unique_ptr<IFileSystemNode> node) {
        throw std::logic_error("Operation not supported");
    }
    virtual void remove(const std::string& name) {
        throw std::logic_error("Operation not supported");
    }
};

/**
 * @brief 2. Leaf (叶子节点)
 * 代表文件，它没有子节点。
 */
class File : public IFileSystemNode {
private:
    std::string name;
public:
    explicit File(const std::string& name) : name(name) {}
    std::string getName() const override { return name; }
    void ls(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "- " << name << std::endl;
    }
};

/**
 * @brief 3. Composite (组合/容器节点)
 * 代表目录，它可以包含文件或其他目录。
 */
class Directory : public IFileSystemNode {
private:
    std::string name;
    std::vector<std::unique_ptr<IFileSystemNode>> children;

public:
    explicit Directory(const std::string& name) : name(name) {}
    std::string getName() const override { return name; }

    void add(std::unique_ptr<IFileSystemNode> node) override {
        children.push_back(std::move(node));
    }

    void ls(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "+ " << name << " (dir)" << std::endl;
        for (const auto& child : children) {
            child->ls(indent + 4);
        }
    }
};

// 4. Client (客户端)
int main() {
    auto root = std::make_unique<Directory>("root");
    auto docs = std::make_unique<Directory>("documents");
    docs->add(std::make_unique<File>("report.docx"));
    docs->add(std::make_unique<File>("resume.pdf"));

    root->add(std::move(docs));
    root->add(std::make_unique<File>("config.sys"));

    std::cout << "--- Client: Listing contents of the root directory ---" << std::endl;
    root->ls();

    return 0;
}
