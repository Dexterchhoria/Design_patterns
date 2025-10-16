#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Implementation Interface
class Device {
public:
    virtual ~Device() = default;
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void setVolume(int volume) = 0;
    virtual int getVolume() const = 0;
    virtual string getDeviceType() const = 0;
};

// Concrete Implementations
class TV : public Device {
private:
    bool on;
    int volume;
    
public:
    TV() : on(false), volume(50) {}
    
    void turnOn() override {
        on = true;
        cout << "TV is now ON" << endl;
    }
    
    void turnOff() override {
        on = false;
        cout << "TV is now OFF" << endl;
    }
    
    void setVolume(int vol) override {
        volume = vol;
        cout << "TV volume set to " << volume << endl;
    }
    
    int getVolume() const override {
        return volume;
    }
    
    string getDeviceType() const override {
        return "TV";
    }
};

class Radio : public Device {
private:
    bool on;
    int volume;
    
public:
    Radio() : on(false), volume(30) {}
    
    void turnOn() override {
        on = true;
        cout << "Radio is now ON" << endl;
    }
    
    void turnOff() override {
        on = false;
        cout << "Radio is now OFF" << endl;
    }
    
    void setVolume(int vol) override {
        volume = vol;
        cout << "Radio volume set to " << volume << endl;
    }
    
    int getVolume() const override {
        return volume;
    }
    
    string getDeviceType() const override {
        return "Radio";
    }
};

// Abstraction
class RemoteControl {
protected:
    unique_ptr<Device> device;
    
public:
    RemoteControl(unique_ptr<Device> dev) : device(move(dev)) {}
    virtual ~RemoteControl() = default;
    
    virtual void togglePower() {
        cout << "Remote: power toggle" << endl;
        device->turnOn();
    }
    
    virtual void volumeUp() {
        cout << "Remote: volume up" << endl;
        device->setVolume(device->getVolume() + 10);
    }
    
    virtual void volumeDown() {
        cout << "Remote: volume down" << endl;
        device->setVolume(device->getVolume() - 10);
    }
};

// Refined Abstraction
class AdvancedRemoteControl : public RemoteControl {
public:
    AdvancedRemoteControl(unique_ptr<Device> dev) : RemoteControl(move(dev)) {}
    
    void mute() {
        cout << "Advanced Remote: muting device" << endl;
        device->setVolume(0);
    }
};

int main() {
    cout << "=== Bridge Pattern ===" << endl << endl;
    
    cout << "Testing basic remote with TV:" << endl;
    RemoteControl basicRemote(make_unique<TV>());
    basicRemote.togglePower();
    basicRemote.volumeUp();
    basicRemote.volumeDown();
    
    cout << "\nTesting advanced remote with Radio:" << endl;
    AdvancedRemoteControl advancedRemote(make_unique<Radio>());
    advancedRemote.togglePower();
    advancedRemote.volumeUp();
    advancedRemote.mute();
    
    return 0;
}
