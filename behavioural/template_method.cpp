#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Abstract Class
class DataProcessor {
public:
    virtual ~DataProcessor() = default;
    
    // Template Method
    void process() {
        cout << "\n=== Starting Data Processing ===" << endl;
        readData();
        processData();
        if (shouldValidate()) {
            validateData();
        }
        saveData();
        cout << "=== Processing Complete ===\n" << endl;
    }
    
protected:
    // Abstract methods (must be implemented)
    virtual void readData() = 0;
    virtual void processData() = 0;
    virtual void saveData() = 0;
    
    // Hook method (optional override)
    virtual bool shouldValidate() const {
        return true;
    }
    
    virtual void validateData() {
        cout << "Validating data..." << endl;
    }
};

// Concrete Class - CSV Processor
class CSVProcessor : public DataProcessor {
protected:
    void readData() override {
        cout << "Reading data from CSV file..." << endl;
    }
    
    void processData() override {
        cout << "Processing CSV data: splitting by commas" << endl;
    }
    
    void saveData() override {
        cout << "Saving processed CSV data to database" << endl;
    }
};

// Concrete Class - JSON Processor
class JSONProcessor : public DataProcessor {
protected:
    void readData() override {
        cout << "Reading data from JSON file..." << endl;
    }
    
    void processData() override {
        cout << "Processing JSON data: parsing objects" << endl;
    }
    
    void saveData() override {
        cout << "Saving processed JSON data to database" << endl;
    }
    
    void validateData() override {
        cout << "Validating JSON schema..." << endl;
    }
};

// Concrete Class - XML Processor (no validation)
class XMLProcessor : public DataProcessor {
protected:
    void readData() override {
        cout << "Reading data from XML file..." << endl;
    }
    
    void processData() override {
        cout << "Processing XML data: parsing tags" << endl;
    }
    
    void saveData() override {
        cout << "Saving processed XML data to database" << endl;
    }
    
    bool shouldValidate() const override {
        return false; // Skip validation for XML
    }
};

int main() {
    cout << "=== Template Method Pattern ===" << endl;
    
    cout << "\n1. Processing CSV file:" << endl;
    CSVProcessor csvProcessor;
    csvProcessor.process();
    
    cout << "\n2. Processing JSON file:" << endl;
    JSONProcessor jsonProcessor;
    jsonProcessor.process();
    
    cout << "\n3. Processing XML file:" << endl;
    XMLProcessor xmlProcessor;
    xmlProcessor.process();
    
    return 0;
}
