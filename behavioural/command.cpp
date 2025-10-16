#include <iostream>
#include <memory>
#include <vector>
#include <string>

using namespace std;

// Receiver - Light
class Light {
private:
    string location;
    
public:
    Light(const string& loc) : location(loc) {}
    
    void on() {
        cout << location << " light is ON" << endl;
    }
    
    void off() {
        cout << location << " light is OFF" << endl;
    }
};

// Receiver - Fan
class Fan {
private:
    string location;
    int speed;
    
public:
    Fan(const string& loc) : location(loc), speed(0) {}
    
    void high() {
        speed = 3;
        cout << location << " fan is on HIGH speed" << endl;
    }
    
    void medium() {
        speed = 2;
        cout << location << " fan is on MEDIUM speed" << endl;
    }
    
    void low() {
        speed = 1;
        cout << location << " fan is on LOW speed" << endl;
    }
    
    void off() {
        speed = 0;
        cout << location << " fan is OFF" << endl;
    }
    
    int getSpeed() const { return speed; }
};

// Command Interface
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

// Concrete Commands
class LightOnCommand : public Command {
private:
    Light* light;
    
public:
    LightOnCommand(Light* l) : light(l) {}
    
    void execute() override {
        light->on();
    }
    
    void undo() override {
        light->off();
    }
};

class LightOffCommand : public Command {
private:
    Light* light;
    
public:
    LightOffCommand(Light* l) : light(l) {}
    
    void execute() override {
        light->off();
    }
    
    void undo() override {
        light->on();
    }
};

class FanHighCommand : public Command {
private:
    Fan* fan;
    int prevSpeed;
    
public:
    FanHighCommand(Fan* f) : fan(f), prevSpeed(0) {}
    
    void execute() override {
        prevSpeed = fan->getSpeed();
        fan->high();
    }
    
    void undo() override {
        if (prevSpeed == 3) fan->high();
        else if (prevSpeed == 2) fan->medium();
        else if (prevSpeed == 1) fan->low();
        else fan->off();
    }
};

// Invoker
class RemoteControl {
private:
    vector<unique_ptr<Command>> commands;
    unique_ptr<Command> lastCommand;
    
public:
    void setCommand(int slot, unique_ptr<Command> cmd) {
        if (slot >= commands.size()) {
            commands.resize(slot + 1);
        }
        commands[slot] = move(cmd);
    }
    
    void pressButton(int slot) {
        if (slot < commands.size() && commands[slot]) {
            commands[slot]->execute();
            lastCommand = move(commands[slot]);
            commands[slot] = move(lastCommand);
        }
    }
    
    void pressUndo() {
        if (lastCommand) {
            cout << "Undoing last command..." << endl;
            lastCommand->undo();
        }
    }
};

int main() {
    cout << "=== Command Pattern ===" << endl << endl;
    
    Light livingRoomLight("Living Room");
    Light bedroomLight("Bedroom");
    Fan livingRoomFan("Living Room");
    
    RemoteControl remote;
    
    remote.setCommand(0, make_unique<LightOnCommand>(&livingRoomLight));
    remote.setCommand(1, make_unique<LightOffCommand>(&livingRoomLight));
    remote.setCommand(2, make_unique<LightOnCommand>(&bedroomLight));
    remote.setCommand(3, make_unique<FanHighCommand>(&livingRoomFan));
    
    cout << "Pressing button 0:" << endl;
    remote.pressButton(0);
    
    cout << "\nPressing button 3:" << endl;
    remote.pressButton(3);
    
    cout << "\nPressing undo:" << endl;
    remote.pressUndo();
    
    cout << "\nPressing button 1:" << endl;
    remote.pressButton(1);
    
    return 0;
}
