#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Component
class FileSystemComponent {
protected:
    string name;
    
public:
    FileSystemComponent(const string& n) : name(n) {}
    virtual ~FileSystemComponent() = default;
    
    virtual void display(int depth = 0) const = 0;
    virtual int getSize() const = 0;
    
    virtual void add(unique_ptr<FileSystemComponent> component) {
        throw runtime_error("Cannot add to a leaf");
    }
    
    virtual void remove(const string& name) {
        throw runtime_error("Cannot remove from a leaf");
    }
};

// Leaf - File
class File : public FileSystemComponent {
private:
    int size;
    
public:
    File(const string& name, int s) : FileSystemComponent(name), size(s) {}
    
    void display(int depth = 0) const override {
        cout << string(depth * 2, ' ') << "- " << name 
             << " (" << size << " KB)" << endl;
    }
    
    int getSize() const override {
        return size;
    }
};

// Composite - Directory
class Directory : public FileSystemComponent {
private:
    vector<unique_ptr<FileSystemComponent>> children;
    
public:
    Directory(const string& name) : FileSystemComponent(name) {}
    
    void add(unique_ptr<FileSystemComponent> component) override {
        children.push_back(move(component));
    }
    
    void remove(const string& targetName) override {
        children.erase(
            remove_if(children.begin(), children.end(),
                [&targetName](const unique_ptr<FileSystemComponent>& comp) {
                    return comp->getSize() == 0; // Simple removal logic
                }),
            children.end()
        );
    }
    
    void display(int depth = 0) const override {
        cout << string(depth * 2, ' ') << "+ " << name 
             << " (" << getSize() << " KB total)" << endl;
        for (const auto& child : children) {
            child->display(depth + 1);
        }
    }
    
    int getSize() const override {
        int totalSize = 0;
        for (const auto& child : children) {
            totalSize += child->getSize();
        }
        return totalSize;
    }
};

int main() {
    cout << "=== Composite Pattern ===" << endl << endl;
    
    // Create root directory
    auto root = make_unique<Directory>("root");
    
    // Add files to root
    root->add(make_unique<File>("readme.txt", 10));
    root->add(make_unique<File>("config.ini", 5));
    
    // Create subdirectories
    auto documents = make_unique<Directory>("documents");
    documents->add(make_unique<File>("report.pdf", 500));
    documents->add(make_unique<File>("presentation.pptx", 2000));
    
    auto pictures = make_unique<Directory>("pictures");
    pictures->add(make_unique<File>("photo1.jpg", 1500));
    pictures->add(make_unique<File>("photo2.jpg", 1800));
    
    auto vacation = make_unique<Directory>("vacation");
    vacation->add(make_unique<File>("beach.jpg", 2200));
    vacation->add(make_unique<File>("sunset.jpg", 1900));
    
    pictures->add(move(vacation));
    
    // Add subdirectories to root
    root->add(move(documents));
    root->add(move(pictures));
    
    // Display file system
    cout << "File System Structure:" << endl;
    root->display();
    
    return 0;
}
