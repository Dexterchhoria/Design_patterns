#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;

// Forward declaration
template<typename T>
class Collection;

// Iterator Interface
template<typename T>
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual T next() = 0;
    virtual void reset() = 0;
};

// Concrete Iterator
template<typename T>
class VectorIterator : public Iterator<T> {
private:
    const vector<T>& collection;
    size_t position;
    
public:
    VectorIterator(const vector<T>& coll) : collection(coll), position(0) {}
    
    bool hasNext() const override {
        return position < collection.size();
    }
    
    T next() override {
        return collection[position++];
    }
    
    void reset() override {
        position = 0;
    }
};

// Reverse Iterator
template<typename T>
class ReverseIterator : public Iterator<T> {
private:
    const vector<T>& collection;
    int position;
    
public:
    ReverseIterator(const vector<T>& coll) 
        : collection(coll), position(coll.size() - 1) {}
    
    bool hasNext() const override {
        return position >= 0;
    }
    
    T next() override {
        return collection[position--];
    }
    
    void reset() override {
        position = collection.size() - 1;
    }
};

// Aggregate Interface
template<typename T>
class Iterable {
public:
    virtual ~Iterable() = default;
    virtual unique_ptr<Iterator<T>> createIterator() const = 0;
    virtual unique_ptr<Iterator<T>> createReverseIterator() const = 0;
};

// Concrete Aggregate
template<typename T>
class Collection : public Iterable<T> {
private:
    vector<T> items;
    
public:
    void add(const T& item) {
        items.push_back(item);
    }
    
    unique_ptr<Iterator<T>> createIterator() const override {
        return make_unique<VectorIterator<T>>(items);
    }
    
    unique_ptr<Iterator<T>> createReverseIterator() const override {
        return make_unique<ReverseIterator<T>>(items);
    }
};

int main() {
    cout << "=== Iterator Pattern ===" << endl << endl;
    
    Collection<string> library;
    library.add("Design Patterns");
    library.add("Clean Code");
    library.add("The Pragmatic Programmer");
    library.add("Refactoring");
    
    cout << "Forward iteration:" << endl;
    auto iterator = library.createIterator();
    while (iterator->hasNext()) {
        cout << "- " << iterator->next() << endl;
    }
    
    cout << "\nReverse iteration:" << endl;
    auto reverseIter = library.createReverseIterator();
    while (reverseIter->hasNext()) {
        cout << "- " << reverseIter->next() << endl;
    }
    
    return 0;
}
