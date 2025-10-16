#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Abstract Products
class Button {
public:
    virtual ~Button() = default;
    virtual void render() const = 0;
};

class Checkbox {
public:
    virtual ~Checkbox() = default;
    virtual void render() const = 0;
};

// Concrete Products - Windows
class WindowsButton : public Button {
public:
    void render() const override {
        cout << "Rendering Windows-style button" << endl;
    }
};

class WindowsCheckbox : public Checkbox {
public:
    void render() const override {
        cout << "Rendering Windows-style checkbox" << endl;
    }
};

// Concrete Products - MacOS
class MacButton : public Button {
public:
    void render() const override {
        cout << "Rendering MacOS-style button" << endl;
    }
};

class MacCheckbox : public Checkbox {
public:
    void render() const override {
        cout << "Rendering MacOS-style checkbox" << endl;
    }
};

// Abstract Factory
class GUIFactory {
public:
    virtual ~GUIFactory() = default;
    virtual unique_ptr<Button> createButton() const = 0;
    virtual unique_ptr<Checkbox> createCheckbox() const = 0;
};

// Concrete Factories
class WindowsFactory : public GUIFactory {
public:
    unique_ptr<Button> createButton() const override {
        return make_unique<WindowsButton>();
    }
    unique_ptr<Checkbox> createCheckbox() const override {
        return make_unique<WindowsCheckbox>();
    }
};

class MacFactory : public GUIFactory {
public:
    unique_ptr<Button> createButton() const override {
        return make_unique<MacButton>();
    }
    unique_ptr<Checkbox> createCheckbox() const override {
        return make_unique<MacCheckbox>();
    }
};

// Client code
class Application {
private:
    unique_ptr<Button> button;
    unique_ptr<Checkbox> checkbox;
    
public:
    Application(const GUIFactory& factory) {
        button = factory.createButton();
        checkbox = factory.createCheckbox();
    }
    
    void render() const {
        button->render();
        checkbox->render();
    }
};

int main() {
    cout << "=== Abstract Factory Pattern ===" << endl << endl;
    
    cout << "Creating Windows Application:" << endl;
    WindowsFactory windowsFactory;
    Application windowsApp(windowsFactory);
    windowsApp.render();
    
    cout << "\nCreating MacOS Application:" << endl;
    MacFactory macFactory;
    Application macApp(macFactory);
    macApp.render();
    
    return 0;
}
