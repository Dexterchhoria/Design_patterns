#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Strategy Interface
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual void pay(double amount) = 0;
};

// Concrete Strategies
class CreditCardPayment : public PaymentStrategy {
private:
    string cardNumber;
    string name;
    
public:
    CreditCardPayment(const string& card, const string& n)
        : cardNumber(card), name(n) {}
    
    void pay(double amount) override {
        cout << "Paid $" << amount << " using Credit Card" << endl;
        cout << "Card: ****" << cardNumber.substr(cardNumber.length() - 4) << endl;
        cout << "Name: " << name << endl;
    }
};

class PayPalPayment : public PaymentStrategy {
private:
    string email;
    
public:
    PayPalPayment(const string& e) : email(e) {}
    
    void pay(double amount) override {
        cout << "Paid $" << amount << " using PayPal" << endl;
        cout << "Email: " << email << endl;
    }
};

class CryptoPayment : public PaymentStrategy {
private:
    string walletAddress;
    
public:
    CryptoPayment(const string& wallet) : walletAddress(wallet) {}
    
    void pay(double amount) override {
        cout << "Paid $" << amount << " using Cryptocurrency" << endl;
        cout << "Wallet: " << walletAddress.substr(0, 10) << "..." << endl;
    }
};

// Context
class ShoppingCart {
private:
    unique_ptr<PaymentStrategy> paymentStrategy;
    double totalAmount;
    
public:
    ShoppingCart() : totalAmount(0) {}
    
    void addItem(double price) {
        totalAmount += price;
        cout << "Item added. Current total: $" << totalAmount << endl;
    }
    
    void setPaymentStrategy(unique_ptr<PaymentStrategy> strategy) {
        paymentStrategy = move(strategy);
    }
    
    void checkout() {
        if (!paymentStrategy) {
            cout << "Please select a payment method!" << endl;
            return;
        }
        
        cout << "\n--- Checkout ---" << endl;
        cout << "Total amount: $" << totalAmount << endl;
        paymentStrategy->pay(totalAmount);
        cout << "Thank you for your purchase!" << endl;
        totalAmount = 0;
    }
};

int main() {
    cout << "=== Strategy Pattern ===" << endl << endl;
    
    ShoppingCart cart;
    
    cout << "Shopping with Credit Card:" << endl;
    cart.addItem(50.0);
    cart.addItem(30.0);
    cart.setPaymentStrategy(
        make_unique<CreditCardPayment>("1234567890123456", "John Doe")
    );
    cart.checkout();
    
    cout << "\n\nShopping with PayPal:" << endl;
    cart.addItem(100.0);
    cart.setPaymentStrategy(
        make_unique<PayPalPayment>("john@example.com")
    );
    cart.checkout();
    
    cout << "\n\nShopping with Crypto:" << endl;
    cart.addItem(75.50);
    cart.setPaymentStrategy(
        make_unique<CryptoPayment>("1A2B3C4D5E6F7G8H9I0J")
    );
    cart.checkout();
    
    return 0;
}
