#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

using namespace std;

class User;

// Mediator Interface
class ChatMediator {
public:
    virtual ~ChatMediator() = default;
    virtual void sendMessage(const string& message, User* sender) = 0;
    virtual void addUser(User* user) = 0;
};

// Colleague
class User {
protected:
    ChatMediator* mediator;
    string name;
    
public:
    User(ChatMediator* med, const string& n) : mediator(med), name(n) {}
    virtual ~User() = default;
    
    string getName() const { return name; }
    
    virtual void send(const string& message) {
        cout << name << " sends: " << message << endl;
        mediator->sendMessage(message, this);
    }
    
    virtual void receive(const string& message, const string& sender) {
        cout << name << " receives from " << sender << ": " << message << endl;
    }
};

// Concrete Mediator
class ChatRoom : public ChatMediator {
private:
    vector<User*> users;
    
public:
    void addUser(User* user) override {
        users.push_back(user);
        cout << user->getName() << " joined the chat room" << endl;
    }
    
    void sendMessage(const string& message, User* sender) override {
        for (User* user : users) {
            if (user != sender) {
                user->receive(message, sender->getName());
            }
        }
    }
};

// Concrete Colleagues
class RegularUser : public User {
public:
    RegularUser(ChatMediator* med, const string& n) : User(med, n) {}
};

class PremiumUser : public User {
public:
    PremiumUser(ChatMediator* med, const string& n) : User(med, n) {}
    
    void receive(const string& message, const string& sender) override {
        cout << "[PREMIUM] " << name << " receives from " << sender 
             << ": " << message << endl;
    }
};

int main() {
    cout << "=== Mediator Pattern ===" << endl << endl;
    
    ChatRoom chatRoom;
    
    RegularUser alice(&chatRoom, "Alice");
    RegularUser bob(&chatRoom, "Bob");
    PremiumUser charlie(&chatRoom, "Charlie");
    
    chatRoom.addUser(&alice);
    chatRoom.addUser(&bob);
    chatRoom.addUser(&charlie);
    
    cout << endl;
    alice.send("Hello everyone!");
    
    cout << endl;
    bob.send("Hi Alice!");
    
    cout << endl;
    charlie.send("Hey folks!");
    
    return 0;
}
