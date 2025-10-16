#include <iostream>
#include <memory>
#include <string>
#include <cmath>

using namespace std;

// Target Interface
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    virtual void play(const string& audioType, const string& fileName) = 0;
};

// Adaptee - Advanced Media Player
class AdvancedMediaPlayer {
public:
    virtual ~AdvancedMediaPlayer() = default;
    virtual void playVlc(const string& fileName) = 0;
    virtual void playMp4(const string& fileName) = 0;
};

// Concrete Adaptees
class VlcPlayer : public AdvancedMediaPlayer {
public:
    void playVlc(const string& fileName) override {
        cout << "Playing VLC file: " << fileName << endl;
    }
    void playMp4(const string& fileName) override {
        // Do nothing
    }
};

class Mp4Player : public AdvancedMediaPlayer {
public:
    void playVlc(const string& fileName) override {
        // Do nothing
    }
    void playMp4(const string& fileName) override {
        cout << "Playing MP4 file: " << fileName << endl;
    }
};

// Adapter
class MediaAdapter : public MediaPlayer {
private:
    unique_ptr<AdvancedMediaPlayer> advancedPlayer;
    
public:
    MediaAdapter(const string& audioType) {
        if (audioType == "vlc") {
            advancedPlayer = make_unique<VlcPlayer>();
        } else if (audioType == "mp4") {
            advancedPlayer = make_unique<Mp4Player>();
        }
    }
    
    void play(const string& audioType, const string& fileName) override {
        if (audioType == "vlc") {
            advancedPlayer->playVlc(fileName);
        } else if (audioType == "mp4") {
            advancedPlayer->playMp4(fileName);
        }
    }
};

// Concrete Target
class AudioPlayer : public MediaPlayer {
private:
    unique_ptr<MediaAdapter> mediaAdapter;
    
public:
    void play(const string& audioType, const string& fileName) override {
        if (audioType == "mp3") {
            cout << "Playing MP3 file: " << fileName << endl;
        } else if (audioType == "vlc" || audioType == "mp4") {
            mediaAdapter = make_unique<MediaAdapter>(audioType);
            mediaAdapter->play(audioType, fileName);
        } else {
            cout << "Invalid media type: " << audioType << endl;
        }
    }
};

int main() {
    cout << "=== Adapter Pattern ===" << endl << endl;
    
    AudioPlayer player;
    
    player.play("mp3", "song.mp3");
    player.play("mp4", "video.mp4");
    player.play("vlc", "movie.vlc");
    player.play("avi", "unknown.avi");
    
    return 0;
}
