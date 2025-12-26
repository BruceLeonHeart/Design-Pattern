#include <iostream>
#include <string>
#include <memory>
#include <map>

// --- 4. Context ---
// Contains information that's global to the interpreter.
using Context = std::map<std::string, int>;

/**
 * @brief 1. AbstractExpression
 * Declares an interface for all expressions.
 */
class IExpression {
public:
    virtual ~IExpression() = default;
    virtual int interpret(const Context& context) const = 0;
};

/**
 * @brief 2. TerminalExpression
 * Represents a number literal.
 */
class NumberExpression : public IExpression {
private:
    int number_;
public:
    explicit NumberExpression(int number) : number_(number) {}
    int interpret(const Context& context) const override {
        return number_;
    }
};

/**
 * @brief 2. TerminalExpression
 * Represents a variable.
 */
class VariableExpression : public IExpression {
private:
    std::string name_;
public:
    explicit VariableExpression(const std::string& name) : name_(name) {}
    int interpret(const Context& context) const override {
        if (context.count(name_)) {
            return context.at(name_);
        }
        // In a real scenario, you might throw an exception for an undefined variable.
        std::cerr << "Warning: Undefined variable '" << name_ << "'. Defaulting to 0." << std::endl;
        return 0;
    }
};

/**
 * @brief 3. NonterminalExpression
 * Represents an addition operation.
 */
class AddExpression : public IExpression {
private:
    std::unique_ptr<IExpression> left_;
    std::unique_ptr<IExpression> right_;
public:
    AddExpression(std::unique_ptr<IExpression> left, std::unique_ptr<IExpression> right)
        : left_(std::move(left)), right_(std::move(right)) {}

    int interpret(const Context& context) const override {
        return left_->interpret(context) + right_->interpret(context);
    }
};

/**
 * @brief 5. Client
 * Builds the Abstract Syntax Tree and invokes the interpreter.
 */
int main() {
    Context context;
    context["a"] = 10;
    context["b"] = 5;
    context["c"] = 2;

    // Building the AST for the expression: a + (b - c)
    // In a real application, a parser would generate this tree from a string.
    auto expression = std::make_unique<AddExpression>(
        std::make_unique<VariableExpression>("a"),
        std::make_unique<AddExpression>( // Let's make it a + (b + c) for simplicity
            std::make_unique<VariableExpression>("b"),
            std::make_unique<VariableExpression>("c")
        )
    );

    std::cout << "Expression: a + (b + c)" << std::endl;
    std::cout << "Context: a=10, b=5, c=2" << std::endl;
    int result = expression->interpret(context);
    std::cout << "Result: " << result << std::endl; // Expected: 10 + (5 + 2) = 17

    return 0;
}
