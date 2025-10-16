#include <iostream>
#include <string>
#include <memory>

using namespace std;

// Subject Interface
class Image {
public:
    virtual ~Image() = default;
    virtual void display() = 0;
};

// Real Subject
class RealImage : public Image {
private:
    string filename;
    
    void loadFromDisk() {
        cout << "Loading image from disk: " << filename << endl;
        // Simulate expensive operation
        cout << "... loading ..." << endl;
    }
    
public:
    RealImage(const string& fname) : filename(fname) {
        loadFromDisk();
    }
    
    void display() override {
        cout << "Displaying image: " << filename << endl;
    }
};

// Proxy
class ProxyImage : public Image {
private:
    string filename;
    unique_ptr<RealImage> realImage;
    
public:
    ProxyImage(const string& fname) : filename(fname), realImage(nullptr) {
        cout << "ProxyImage created for: " << filename << " (not loaded yet)" << endl;
    }
    
    void display() override {
        if (!realImage) {
            cout << "First access - loading real image..." << endl;
            realImage = make_unique<RealImage>(filename);
        }
        realImage->display();
    }
};

// Protection Proxy Example
class Document {
public:
    virtual ~Document() = default;
    virtual void display() = 0;
    virtual void edit() = 0;
};

class RealDocument : public Document {
private:
    string content;
    
public:
    RealDocument(const string& c) : content(c) {}
    
    void display() override {
        cout << "Document content: " << content << endl;
    }
    
    void edit() override {
        cout << "Editing document..." << endl;
        content += " [EDITED]";
    }
};

class ProtectedDocumentProxy : public Document {
private:
    unique_ptr<RealDocument> realDoc;
    string userRole;
    
public:
    ProtectedDocumentProxy(const string& content, const string& role)
        : realDoc(make_unique<RealDocument>(content)), userRole(role) {}
    
    void display() override {
        realDoc->display();
    }
    
    void edit() override {
        if (userRole == "admin" || userRole == "editor") {
            realDoc->edit();
        } else {
            cout << "Access Denied: You don't have permission to edit!" << endl;
        }
    }
};

int main() {
    cout << "=== Proxy Pattern ===" << endl << endl;
    
    cout << "--- Virtual Proxy (Lazy Loading) ---" << endl;
    ProxyImage image1("photo1.jpg");
    ProxyImage image2("photo2.jpg");
    
    cout << "\nDisplaying image1 for the first time:" << endl;
    image1.display();
    
    cout << "\nDisplaying image1 again (cached):" << endl;
    image1.display();
    
    cout << "\nDisplaying image2 for the first time:" << endl;
    image2.display();
    
    cout << "\n--- Protection Proxy (Access Control) ---" << endl;
    
    cout << "\nViewer trying to access document:" << endl;
    ProtectedDocumentProxy doc1("Confidential Report", "viewer");
    doc1.display();
    doc1.edit();
    
    cout << "\nAdmin trying to access document:" << endl;
    ProtectedDocumentProxy doc2("Confidential Report", "admin");
    doc2.display();
    doc2.edit();
    doc2.display();
    
    return 0;
}
