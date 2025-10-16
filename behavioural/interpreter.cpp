#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

using namespace std;

// Context
class Context {
private:
    unordered_map<string, int> variables;
    
public:
    void setVariable(const string& name, int value) {
        variables[name] = value;
    }
    
    int getVariable(const string& name) const {
        auto it = variables.find(name);
        return (it != variables.end()) ? it->second : 0;
    }
};

// Abstract Expression
class Expression {
public:
    virtual ~Expression() = default;
    virtual int interpret(const Context& context) const = 0;
};

// Terminal Expression - Number
class NumberExpression : public Expression {
private:
    int number;
    
public:
    NumberExpression(int num) : number(num) {}
    
    int interpret(const Context& context) const override {
        return number;
    }
};

// Terminal Expression - Variable
class VariableExpression : public Expression {
private:
    string name;
    
public:
    VariableExpression(const string& n) : name(n) {}
    
    int interpret(const Context& context) const override {
        return context.getVariable(name);
    }
};

// Non-terminal Expression - Add
class AddExpression : public Expression {
private:
    unique_ptr<Expression> left;
    unique_ptr<Expression> right;
    
public:
    AddExpression(unique_ptr<Expression> l, unique_ptr<Expression> r)
        : left(move(l)), right(move(r)) {}
    
    int interpret(const Context& context) const override {
        return left->interpret(context) + right->interpret(context);
    }
};

// Non-terminal Expression - Subtract
class SubtractExpression : public Expression {
private:
    unique_ptr<Expression> left;
    unique_ptr<Expression> right;
    
public:
    SubtractExpression(unique_ptr<Expression> l, unique_ptr<Expression> r)
        : left(move(l)), right(move(r)) {}
    
    int interpret(const Context& context) const override {
        return left->interpret(context) - right->interpret(context);
    }
};

// Non-terminal Expression - Multiply
class MultiplyExpression : public Expression {
private:
    unique_ptr<Expression> left;
    unique_ptr<Expression> right;
    
public:
    MultiplyExpression(unique_ptr<Expression> l, unique_ptr<Expression> r)
        : left(move(l)), right(move(r)) {}
    
    int interpret(const Context& context) const override {
        return left->interpret(context) * right->interpret(context);
    }
};

int main() {
    cout << "=== Interpreter Pattern ===" << endl << endl;
    
    Context context;
    context.setVariable("x", 10);
    context.setVariable("y", 5);
    context.setVariable("z", 2);
    
    // Expression: (x + y) * z
    auto expr1 = make_unique<MultiplyExpression>(
        make_unique<AddExpression>(
            make_unique<VariableExpression>("x"),
            make_unique<VariableExpression>("y")
        ),
        make_unique<VariableExpression>("z")
    );
    
    cout << "Expression: (x + y) * z" << endl;
    cout << "Where x=10, y=5, z=2" << endl;
    cout << "Result: " << expr1->interpret(context) << endl;
    
    // Expression: x - (y + 3)
    auto expr2 = make_unique<SubtractExpression>(
        make_unique<VariableExpression>("x"),
        make_unique<AddExpression>(
            make_unique<VariableExpression>("y"),
            make_unique<NumberExpression>(3)
        )
    );
    
    cout << "\nExpression: x - (y + 3)" << endl;
    cout << "Where x=10, y=5" << endl;
    cout << "Result: " << expr2->interpret(context) << endl;
    
    return 0;
}
