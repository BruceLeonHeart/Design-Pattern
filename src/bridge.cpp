#include <iostream>
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 2. Implementor (实现部分接口)
 * 定义了底层实现类的接口。这个接口不必与 Abstraction 的接口完全一致。
 * 它定义了渲染图形所需的基础操作。
 */
class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void renderCircle(float radius) = 0;
    virtual void renderSquare(float side) = 0;
};

/**
 * @brief 3. ConcreteImplementor (具体实现)
 * 实现了 Implementor 接口。这里是使用矢量图形API进行渲染。
 */
class VectorRenderer : public Renderer {
public:
    void renderCircle(float radius) override {
        std::cout << "Drawing a circle of radius " << radius << " as vector graphics." << std::endl;
    }
    void renderSquare(float side) override {
        std::cout << "Drawing a square with side " << side << " as vector graphics." << std::endl;
    }
};

/**
 * @brief 3. ConcreteImplementor (具体实现)
 * 实现了 Implementor 接口。这里是使用光栅（像素）图形API进行渲染。
 */
class RasterRenderer : public Renderer {
public:
    void renderCircle(float radius) override {
        std::cout << "Drawing a circle of radius " << radius << " as pixels (raster)." << std::endl;
    }
    void renderSquare(float side) override {
        std::cout << "Drawing a square with side " << side << " as pixels (raster)." << std::endl;
    }
};

/**
 * @brief 1. Abstraction (抽象部分)
 * 定义了高层抽象接口，并持有一个对 Implementor 的引用，这就是“桥”。
 */
class Shape {
protected:
    Renderer& renderer; // 这就是桥接模式中的“桥”

public:
    Shape(Renderer& renderer) : renderer(renderer) {}
    virtual ~Shape() = default;
    virtual void draw() = 0;
};

/**
 * @brief 4. RefinedAbstraction (精确抽象)
 * 扩展了 Abstraction 接口。
 */
class Circle : public Shape {
private:
    float radius;
public:
    Circle(Renderer& renderer, float radius) : Shape(renderer), radius(radius) {}
    void draw() override { renderer.renderCircle(radius); }
};

class Square : public Shape {
private:
    float side;
public:
    Square(Renderer& renderer, float side) : Shape(renderer), side(side) {}
    void draw() override { renderer.renderSquare(side); }
};

// 5. Client (客户端)
int main() {
    RasterRenderer raster;
    VectorRenderer vector;

    Circle raster_circle(raster, 5.5f);
    Square vector_square(vector, 10.0f);

    std::cout << "--- Client: Using Bridge Pattern ---" << std::endl;
    raster_circle.draw();
    vector_square.draw();

    // 我们可以轻松地切换实现，而无需创建新类
    Circle vector_circle(vector, 8.0f);
    std::cout << "\n--- Switching implementation ---" << std::endl;
    vector_circle.draw();

    return 0;
}
