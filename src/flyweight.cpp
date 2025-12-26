#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

/**
 * @brief 1. The Flyweight Class
 * This contains the part of the original object's state that can be shared.
 * It's called the "intrinsic" state.
 */
class TreeType {
private:
    std::string name;
    std::string color;
    std::string texture; // Imagine this is heavy data (e.g., a texture file)

public:
    TreeType(const std::string& name, const std::string& color, const std::string& texture)
        : name(name), color(color), texture(texture) {
        std::cout << "Creating a new TreeType (Flyweight): " << name << std::endl;
    }

    // The method that uses the extrinsic state passed by the client.
    void draw(int x, int y) const {
        std::cout << "Drawing a " << name << " (" << color << ", texture: " << texture
                  << ") at position (" << x << ", " << y << ")" << std::endl;
    }
};

/**
 * @brief 2. The Flyweight Factory
 * Creates and manages flyweight objects. It ensures that flyweights are shared.
 */
class TreeFactory {
private:
    std::map<std::string, std::shared_ptr<TreeType>> treeTypes;

public:
    std::shared_ptr<TreeType> getTreeType(const std::string& name, const std::string& color, const std::string& texture) {
        std::string key = name + "_" + color; // A simple key for the map
        if (treeTypes.find(key) == treeTypes.end()) {
            std::cout << "Factory: Can't find a flyweight for key '" << key << "'. Creating a new one." << std::endl;
            treeTypes[key] = std::make_shared<TreeType>(name, color, texture);
        } else {
            std::cout << "Factory: Reusing existing flyweight for key '" << key << "'." << std::endl;
        }
        return treeTypes[key];
    }

    void listFlyweights() const {
        std::cout << "\nFactory has " << treeTypes.size() << " flyweights:" << std::endl;
        for (const auto& pair : treeTypes) {
            std::cout << "  - " << pair.first << std::endl;
        }
    }
};

// This class holds the extrinsic state and a reference to the flyweight.
class Tree {
private:
    int x;
    int y;
    std::shared_ptr<const TreeType> type; // Reference to the shared flyweight

public:
    Tree(int x, int y, std::shared_ptr<const TreeType> type) : x(x), y(y), type(std::move(type)) {}

    void draw() const {
        type->draw(x, y);
    }
};

// 3. The Client
class Forest {
private:
    std::vector<Tree> trees;

public:
    void plantTree(int x, int y, const std::string& name, const std::string& color, const std::string& texture, TreeFactory& factory) {
        std::shared_ptr<const TreeType> type = factory.getTreeType(name, color, texture);
        trees.emplace_back(x, y, type);
    }

    void draw() const {
        for (const auto& tree : trees) {
            tree.draw();
        }
    }
};

int main() {
    TreeFactory factory;
    Forest forest;

    std::cout << "--- Client: Planting trees ---" << std::endl;
    // Plant 5 oak trees. The TreeType object for "Oak" will only be created once.
    forest.plantTree(10, 20, "Oak", "Green", "oak_texture.jpg", factory);
    forest.plantTree(50, 80, "Oak", "Green", "oak_texture.jpg", factory);
    forest.plantTree(30, 120, "Oak", "Green", "oak_texture.jpg", factory);

    // Plant 3 pine trees. The TreeType for "Pine" will be created once.
    forest.plantTree(40, 30, "Pine", "Dark Green", "pine_texture.png", factory);
    forest.plantTree(90, 60, "Pine", "Dark Green", "pine_texture.png", factory);

    factory.listFlyweights();

    std::cout << "\n--- Client: Drawing the forest ---" << std::endl;
    forest.draw();

    return 0;
}
