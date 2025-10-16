#include <iostream>
#include <memory>
#include <string>

using namespace std;

enum class Priority {
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

class SupportRequest {
public:
    Priority priority;
    string description;
    
    SupportRequest(Priority p, const string& desc) 
        : priority(p), description(desc) {}
};

// Handler Interface
class SupportHandler {
protected:
    unique_ptr<SupportHandler> nextHandler;
    
public:
    virtual ~SupportHandler() = default;
    
    void setNext(unique_ptr<SupportHandler> handler) {
        nextHandler = move(handler);
    }
    
    virtual void handleRequest(const SupportRequest& request) {
        if (nextHandler) {
            nextHandler->handleRequest(request);
        } else {
            cout << "No handler available for this request!" << endl;
        }
    }
};

// Concrete Handlers
class LevelOneSupport : public SupportHandler {
public:
    void handleRequest(const SupportRequest& request) override {
        if (request.priority == Priority::LOW) {
            cout << "Level 1 Support: Handling LOW priority request - " 
                 << request.description << endl;
        } else {
            cout << "Level 1 Support: Escalating request..." << endl;
            SupportHandler::handleRequest(request);
        }
    }
};

class LevelTwoSupport : public SupportHandler {
public:
    void handleRequest(const SupportRequest& request) override {
        if (request.priority == Priority::MEDIUM) {
            cout << "Level 2 Support: Handling MEDIUM priority request - " 
                 << request.description << endl;
        } else {
            cout << "Level 2 Support: Escalating request..." << endl;
            SupportHandler::handleRequest(request);
        }
    }
};

class LevelThreeSupport : public SupportHandler {
public:
    void handleRequest(const SupportRequest& request) override {
        if (request.priority == Priority::HIGH) {
            cout << "Level 3 Support: Handling HIGH priority request - " 
                 << request.description << endl;
        } else {
            cout << "Level 3 Support: Escalating to management..." << endl;
            SupportHandler::handleRequest(request);
        }
    }
};

class ManagementSupport : public SupportHandler {
public:
    void handleRequest(const SupportRequest& request) override {
        cout << "Management: Handling CRITICAL priority request - " 
             << request.description << endl;
    }
};

int main() {
    cout << "=== Chain of Responsibility Pattern ===" << endl << endl;
    
    // Build the chain
    auto level1 = make_unique<LevelOneSupport>();
    auto level2 = make_unique<LevelTwoSupport>();
    auto level3 = make_unique<LevelThreeSupport>();
    auto management = make_unique<ManagementSupport>();
    
    level1->setNext(move(level2));
    level1->setNext(move(level3));
    level1->setNext(move(management));
    
    // Actually build correctly
    auto handler = make_unique<LevelOneSupport>();
    auto l2 = make_unique<LevelTwoSupport>();
    auto l3 = make_unique<LevelThreeSupport>();
    auto mgmt = make_unique<ManagementSupport>();
    
    l3->setNext(move(mgmt));
    l2->setNext(move(l3));
    handler->setNext(move(l2));
    
    // Process requests
    cout << "Request 1:" << endl;
    handler->handleRequest(SupportRequest(Priority::LOW, "Password reset"));
    
    cout << "\nRequest 2:" << endl;
    handler->handleRequest(SupportRequest(Priority::MEDIUM, "Software installation issue"));
    
    cout << "\nRequest 3:" << endl;
    handler->handleRequest(SupportRequest(Priority::HIGH, "Server down"));
    
    cout << "\nRequest 4:" << endl;
    handler->handleRequest(SupportRequest(Priority::CRITICAL, "Data breach detected"));
    
    return 0;
}
