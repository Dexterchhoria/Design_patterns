#include <iostream>
#include <mutex>
#include <string>

using namespace std;

class Singleton {
private:
    static Singleton* instance;
    static mutex mutex_;
    string value;

    // Private constructor to prevent direct instantiation
    Singleton(const string val) : value(val) {
        cout << "Singleton instance created with value: " << value << endl;
    }

    // Delete copy constructor and assignment operator
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    // Thread-safe getInstance method
    static Singleton* getInstance(const string& value) {
        lock_guard<mutex> lock(mutex_);
        if (instance == nullptr) {
            instance = new Singleton(value);
        }
        return instance;
    }

    void setValue(const string& val) {
        value = val;
    }

    string getValue() const {
        return value;
    }

    void displayInfo() const {
        cout << "Singleton value: " << value << endl;
    }
};

// Initialize static members
Singleton* Singleton::instance = nullptr;
mutex Singleton::mutex_;

int main() {
    cout << "Creating first instance..." << endl;
    Singleton* s1 = Singleton::getInstance("First Instance");
    s1->displayInfo();

    cout << "\nTrying to create second instance..." << endl;
    Singleton* s2 = Singleton::getInstance("Second Instance");
    s2->displayInfo();

    cout << "\nChecking if both pointers point to the same instance..." << endl;
    if (s1 == s2) {
        cout << "Both pointers point to the same instance!" << endl;
    }

    return 0;
}
