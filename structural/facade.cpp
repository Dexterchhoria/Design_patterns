#include <iostream>
#include <string>

using namespace std;

// Subsystem Classes
class DVDPlayer {
public:
    void on() {
        cout << "DVD Player: Turning on" << endl;
    }
    
    void play(const string& movie) {
        cout << "DVD Player: Playing '" << movie << "'" << endl;
    }
    
    void stop() {
        cout << "DVD Player: Stopping playback" << endl;
    }
    
    void off() {
        cout << "DVD Player: Turning off" << endl;
    }
};

class Amplifier {
public:
    void on() {
        cout << "Amplifier: Turning on" << endl;
    }
    
    void setVolume(int level) {
        cout << "Amplifier: Setting volume to " << level << endl;
    }
    
    void off() {
        cout << "Amplifier: Turning off" << endl;
    }
};

class Projector {
public:
    void on() {
        cout << "Projector: Turning on" << endl;
    }
    
    void wideScreenMode() {
        cout << "Projector: Setting widescreen mode" << endl;
    }
    
    void off() {
        cout << "Projector: Turning off" << endl;
    }
};

class Lights {
public:
    void dim(int level) {
        cout << "Lights: Dimming to " << level << "%" << endl;
    }
    
    void on() {
        cout << "Lights: Turning on to full brightness" << endl;
    }
};

class Screen {
public:
    void down() {
        cout << "Screen: Going down" << endl;
    }
    
    void up() {
        cout << "Screen: Going up" << endl;
    }
};

// Facade
class HomeTheaterFacade {
private:
    DVDPlayer dvd;
    Amplifier amp;
    Projector projector;
    Lights lights;
    Screen screen;
    
public:
    void watchMovie(const string& movie) {
        cout << "\n=== Get ready to watch a movie... ===" << endl;
        lights.dim(10);
        screen.down();
        projector.on();
        projector.wideScreenMode();
        amp.on();
        amp.setVolume(5);
        dvd.on();
        dvd.play(movie);
        cout << "=== Enjoy your movie! ===\n" << endl;
    }
    
    void endMovie() {
        cout << "\n=== Shutting down movie theater... ===" << endl;
        dvd.stop();
        dvd.off();
        amp.off();
        projector.off();
        screen.up();
        lights.on();
        cout << "=== Movie theater is off ===\n" << endl;
    }
};

int main() {
    cout << "=== Facade Pattern ===" << endl;
    
    HomeTheaterFacade homeTheater;
    
    homeTheater.watchMovie("Inception");
    
    cout << "... 2 hours later ..." << endl;
    
    homeTheater.endMovie();
    
    return 0;
}
