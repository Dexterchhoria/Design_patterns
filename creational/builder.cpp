#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Product
class Computer {
private:
    string cpu;
    string ram;
    string storage;
    string gpu;
    string motherboard;
    
public:
    void setCPU(const string& c) { cpu = c; }
    void setRAM(const string& r) { ram = r; }
    void setStorage(const string& s) { storage = s; }
    void setGPU(const string& g) { gpu = g; }
    void setMotherboard(const string& m) { motherboard = m; }
    
    void showSpecs() const {
        cout << "\n=== Computer Specifications ===" << endl;
        cout << "CPU: " << cpu << endl;
        cout << "RAM: " << ram << endl;
        cout << "Storage: " << storage << endl;
        cout << "GPU: " << gpu << endl;
        cout << "Motherboard: " << motherboard << endl;
        cout << "==============================\n" << endl;
    }
};

// Builder Interface
class ComputerBuilder {
protected:
    unique_ptr<Computer> computer;
    
public:
    ComputerBuilder() { computer = make_unique<Computer>(); }
    virtual ~ComputerBuilder() = default;
    
    virtual void buildCPU() = 0;
    virtual void buildRAM() = 0;
    virtual void buildStorage() = 0;
    virtual void buildGPU() = 0;
    virtual void buildMotherboard() = 0;
    
    unique_ptr<Computer> getComputer() {
        return move(computer);
    }
};

// Concrete Builder - Gaming PC
class GamingComputerBuilder : public ComputerBuilder {
public:
    void buildCPU() override {
        computer->setCPU("Intel Core i9-13900K");
    }
    void buildRAM() override {
        computer->setRAM("32GB DDR5");
    }
    void buildStorage() override {
        computer->setStorage("2TB NVMe SSD");
    }
    void buildGPU() override {
        computer->setGPU("NVIDIA RTX 4090");
    }
    void buildMotherboard() override {
        computer->setMotherboard("ASUS ROG MAXIMUS Z790");
    }
};

// Concrete Builder - Office PC
class OfficeComputerBuilder : public ComputerBuilder {
public:
    void buildCPU() override {
        computer->setCPU("Intel Core i5-12400");
    }
    void buildRAM() override {
        computer->setRAM("16GB DDR4");
    }
    void buildStorage() override {
        computer->setStorage("512GB SATA SSD");
    }
    void buildGPU() override {
        computer->setGPU("Integrated Graphics");
    }
    void buildMotherboard() override {
        computer->setMotherboard("ASUS Prime B660M");
    }
};

// Director
class ComputerDirector {
private:
    ComputerBuilder* builder;
    
public:
    void setBuilder(ComputerBuilder* b) {
        builder = b;
    }
    
    unique_ptr<Computer> construct() {
        builder->buildMotherboard();
        builder->buildCPU();
        builder->buildRAM();
        builder->buildStorage();
        builder->buildGPU();
        return builder->getComputer();
    }
};

int main() {
    cout << "=== Builder Pattern ===" << endl;
    
    ComputerDirector director;
    
    cout << "\nBuilding Gaming Computer:" << endl;
    GamingComputerBuilder gamingBuilder;
    director.setBuilder(&gamingBuilder);
    unique_ptr<Computer> gamingPC = director.construct();
    gamingPC->showSpecs();
    
    cout << "Building Office Computer:" << endl;
    OfficeComputerBuilder officeBuilder;
    director.setBuilder(&officeBuilder);
    unique_ptr<Computer> officePC = director.construct();
    officePC->showSpecs();
    
    return 0;
}
