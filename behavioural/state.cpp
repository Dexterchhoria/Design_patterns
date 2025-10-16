#include <iostream>
#include <memory>
#include <string>

using namespace std;

class VendingMachine;

// State Interface
class State {
public:
    virtual ~State() = default;
    virtual void insertCoin(VendingMachine* machine) = 0;
    virtual void selectProduct(VendingMachine* machine) = 0;
    virtual void dispense(VendingMachine* machine) = 0;
    virtual string getStateName() const = 0;
};

// Context
class VendingMachine {
private:
    unique_ptr<State> currentState;
    int productCount;
    
public:
    VendingMachine(int count);
    
    void setState(unique_ptr<State> state) {
        cout << "State changed to: " << state->getStateName() << endl;
        currentState = move(state);
    }
    
    void insertCoin() {
        currentState->insertCoin(this);
    }
    
    void selectProduct() {
        currentState->selectProduct(this);
    }
    
    void dispense() {
        currentState->dispense(this);
    }
    
    int getProductCount() const { return productCount; }
    void releaseProduct() { productCount--; }
};

// Concrete States
class NoCoinState : public State {
public:
    void insertCoin(VendingMachine* machine) override;
    
    void selectProduct(VendingMachine* machine) override {
        cout << "Please insert a coin first!" << endl;
    }
    
    void dispense(VendingMachine* machine) override {
        cout << "Please insert a coin first!" << endl;
    }
    
    string getStateName() const override { return "No Coin"; }
};

class HasCoinState : public State {
public:
    void insertCoin(VendingMachine* machine) override {
        cout << "Coin already inserted!" << endl;
    }
    
    void selectProduct(VendingMachine* machine) override;
    
    void dispense(VendingMachine* machine) override {
        cout << "Please select a product first!" << endl;
    }
    
    string getStateName() const override { return "Has Coin"; }
};

class DispensingState : public State {
public:
    void insertCoin(VendingMachine* machine) override {
        cout << "Please wait, dispensing product..." << endl;
    }
    
    void selectProduct(VendingMachine* machine) override {
        cout << "Please wait, dispensing product..." << endl;
    }
    
    void dispense(VendingMachine* machine) override;
    
    string getStateName() const override { return "Dispensing"; }
};

class SoldOutState : public State {
public:
    void insertCoin(VendingMachine* machine) override {
        cout << "Machine is sold out! Returning coin..." << endl;
    }
    
    void selectProduct(VendingMachine* machine) override {
        cout << "Machine is sold out!" << endl;
    }
    
    void dispense(VendingMachine* machine) override {
        cout << "Machine is sold out!" << endl;
    }
    
    string getStateName() const override { return "Sold Out"; }
};

// VendingMachine constructor implementation
VendingMachine::VendingMachine(int count) : productCount(count) {
    if (count > 0) {
        currentState = make_unique<NoCoinState>();
        cout << "Vending machine initialized with " << count << " products" << endl;
    } else {
        currentState = make_unique<SoldOutState>();
        cout << "Vending machine is sold out" << endl;
    }
}

// State method implementations
void NoCoinState::insertCoin(VendingMachine* machine) {
    cout << "Coin inserted" << endl;
    machine->setState(make_unique<HasCoinState>());
}

void HasCoinState::selectProduct(VendingMachine* machine) {
    cout << "Product selected" << endl;
    machine->setState(make_unique<DispensingState>());
    machine->dispense();
}

void DispensingState::dispense(VendingMachine* machine) {
    cout << "Dispensing product..." << endl;
    machine->releaseProduct();
    
    if (machine->getProductCount() > 0) {
        machine->setState(make_unique<NoCoinState>());
    } else {
        cout << "Last product dispensed!" << endl;
        machine->setState(make_unique<SoldOutState>());
    }
}

int main() {
    cout << "=== State Pattern ===" << endl << endl;
    
    VendingMachine machine(2);
    
    cout << "\nTransaction 1:" << endl;
    machine.insertCoin();
    machine.selectProduct();
    
    cout << "\nTransaction 2:" << endl;
    machine.insertCoin();
    machine.selectProduct();
    
    cout << "\nTransaction 3 (sold out):" << endl;
    machine.insertCoin();
    
    return 0;
}
