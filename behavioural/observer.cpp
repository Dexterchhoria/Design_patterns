#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

using namespace std;

// Observer Interface
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const string& message) = 0;
};

// Subject Interface
class Subject {
public:
    virtual ~Subject() = default;
    virtual void attach(Observer* observer) = 0;
    virtual void detach(Observer* observer) = 0;
    virtual void notify() = 0;
};

// Concrete Subject
class NewsAgency : public Subject {
private:
    vector<Observer*> observers;
    string latestNews;
    
public:
    void attach(Observer* observer) override {
        observers.push_back(observer);
        cout << "Observer subscribed" << endl;
    }
    
    void detach(Observer* observer) override {
        observers.erase(
            remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
        cout << "Observer unsubscribed" << endl;
    }
    
    void notify() override {
        cout << "\nNotifying all subscribers..." << endl;
        for (Observer* observer : observers) {
            observer->update(latestNews);
        }
    }
    
    void setNews(const string& news) {
        cout << "\nBreaking News: " << news << endl;
        latestNews = news;
        notify();
    }
};

// Concrete Observers
class EmailSubscriber : public Observer {
private:
    string email;
    
public:
    EmailSubscriber(const string& e) : email(e) {}
    
    void update(const string& message) override {
        cout << "Email sent to " << email << ": " << message << endl;
    }
};

class SMSSubscriber : public Observer {
private:
    string phoneNumber;
    
public:
    SMSSubscriber(const string& phone) : phoneNumber(phone) {}
    
    void update(const string& message) override {
        cout << "SMS sent to " << phoneNumber << ": " << message << endl;
    }
};

class AppNotificationSubscriber : public Observer {
private:
    string username;
    
public:
    AppNotificationSubscriber(const string& user) : username(user) {}
    
    void update(const string& message) override {
        cout << "App notification for " << username << ": " << message << endl;
    }
};

int main() {
    cout << "=== Observer Pattern ===" << endl << endl;
    
    NewsAgency agency;
    
    EmailSubscriber emailSub("user@example.com");
    SMSSubscriber smsSub("+1234567890");
    AppNotificationSubscriber appSub("john_doe");
    
    cout << "Subscribing observers:" << endl;
    agency.attach(&emailSub);
    agency.attach(&smsSub);
    agency.attach(&appSub);
    
    agency.setNews("Stock market reaches all-time high!");
    
    agency.setNews("New technology breakthrough announced!");
    
    cout << "\nUnsubscribing SMS subscriber:" << endl;
    agency.detach(&smsSub);
    
    agency.setNews("Weather alert: Heavy rain expected!");
    
    return 0;
}
