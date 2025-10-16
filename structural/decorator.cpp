#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Component Interface
class Coffee {
public:
    virtual ~Coffee() = default;
    virtual string getDescription() const = 0;
    virtual double getCost() const = 0;
};

// Concrete Component
class SimpleCoffee : public Coffee {
public:
    string getDescription() const override {
        return "Simple Coffee";
    }
    
    double getCost() const override {
        return 2.0;
    }
};

// Base Decorator
class CoffeeDecorator : public Coffee {
protected:
    unique_ptr<Coffee> coffee;
    
public:
    CoffeeDecorator(unique_ptr<Coffee> c) : coffee(move(c)) {}
    
    string getDescription() const override {
        return coffee->getDescription();
    }
    
    double getCost() const override {
        return coffee->getCost();
    }
};

// Concrete Decorators
class Milk : public CoffeeDecorator {
public:
    Milk(unique_ptr<Coffee> c) : CoffeeDecorator(move(c)) {}
    
    string getDescription() const override {
        return coffee->getDescription() + ", Milk";
    }
    
    double getCost() const override {
        return coffee->getCost() + 0.5;
    }
};

class Sugar : public CoffeeDecorator {
public:
    Sugar(unique_ptr<Coffee> c) : CoffeeDecorator(move(c)) {}
    
    string getDescription() const override {
        return coffee->getDescription() + ", Sugar";
    }
    
    double getCost() const override {
        return coffee->getCost() + 0.2;
    }
};

class WhippedCream : public CoffeeDecorator {
public:
    WhippedCream(unique_ptr<Coffee> c) : CoffeeDecorator(move(c)) {}
    
    string getDescription() const override {
        return coffee->getDescription() + ", Whipped Cream";
    }
    
    double getCost() const override {
        return coffee->getCost() + 0.7;
    }
};

class Caramel : public CoffeeDecorator {
public:
    Caramel(unique_ptr<Coffee> c) : CoffeeDecorator(move(c)) {}
    
    string getDescription() const override {
        return coffee->getDescription() + ", Caramel";
    }
    
    double getCost() const override {
        return coffee->getCost() + 0.6;
    }
};

void printCoffee(const Coffee& coffee) {
    cout << coffee.getDescription() << " - $" << coffee.getCost() << endl;
}

int main() {
    cout << "=== Decorator Pattern ===" << endl << endl;
    
    // Simple coffee
    auto coffee1 = make_unique<SimpleCoffee>();
    printCoffee(*coffee1);
    
    // Coffee with milk
    auto coffee2 = make_unique<Milk>(make_unique<SimpleCoffee>());
    printCoffee(*coffee2);
    
    // Coffee with milk and sugar
    auto coffee3 = make_unique<Sugar>(
        make_unique<Milk>(make_unique<SimpleCoffee>())
    );
    printCoffee(*coffee3);
    
    // Fully loaded coffee
    auto coffee4 = make_unique<Caramel>(
        make_unique<WhippedCream>(
            make_unique<Sugar>(
                make_unique<Milk>(make_unique<SimpleCoffee>())
            )
        )
    );
    printCoffee(*coffee4);
    
    return 0;
}
