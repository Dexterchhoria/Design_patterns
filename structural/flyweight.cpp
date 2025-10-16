#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>

using namespace std;

// Flyweight - shared state
class TreeType {
private:
    string name;
    string color;
    string texture;
    
public:
    TreeType(const string& n, const string& c, const string& t)
        : name(n), color(c), texture(t) {
        cout << "Creating TreeType: " << name << endl;
    }
    
    void draw(int x, int y) const {
        cout << "Drawing " << name << " tree [" << color << ", " << texture 
             << "] at (" << x << "," << y << ")" << endl;
    }
    
    string getName() const { return name; }
};

// Flyweight Factory
class TreeFactory {
private:
    unordered_map<string, shared_ptr<TreeType>> treeTypes;
    
public:
    shared_ptr<TreeType> getTreeType(const string& name, 
                                      const string& color, 
                                      const string& texture) {
        string key = name + "_" + color + "_" + texture;
        
        auto it = treeTypes.find(key);
        if (it == treeTypes.end()) {
            auto treeType = make_shared<TreeType>(name, color, texture);
            treeTypes[key] = treeType;
            return treeType;
        }
        
        cout << "Reusing existing TreeType: " << name << endl;
        return it->second;
    }
    
    int getTotalTreeTypes() const {
        return treeTypes.size();
    }
};

// Context - unique state
class Tree {
private:
    int x, y;
    shared_ptr<TreeType> type;
    
public:
    Tree(int posX, int posY, shared_ptr<TreeType> treeType)
        : x(posX), y(posY), type(treeType) {}
    
    void draw() const {
        type->draw(x, y);
    }
};

// Forest - manages trees
class Forest {
private:
    vector<unique_ptr<Tree>> trees;
    TreeFactory factory;
    
public:
    void plantTree(int x, int y, const string& name, 
                   const string& color, const string& texture) {
        auto type = factory.getTreeType(name, color, texture);
        auto tree = make_unique<Tree>(x, y, type);
        trees.push_back(move(tree));
    }
    
    void draw() const {
        for (const auto& tree : trees) {
            tree->draw();
        }
    }
    
    void printStats() const {
        cout << "\nForest Statistics:" << endl;
        cout << "Total trees planted: " << trees.size() << endl;
        cout << "Unique tree types: " << factory.getTotalTreeTypes() << endl;
        cout << "Memory saved by using Flyweight pattern!" << endl;
    }
};

int main() {
    cout << "=== Flyweight Pattern ===" << endl << endl;
    
    Forest forest;
    
    // Plant many trees (most will share the same TreeType)
    forest.plantTree(10, 20, "Oak", "Green", "Rough");
    forest.plantTree(30, 40, "Oak", "Green", "Rough");
    forest.plantTree(50, 60, "Pine", "Dark Green", "Smooth");
    forest.plantTree(70, 80, "Oak", "Green", "Rough");
    forest.plantTree(90, 100, "Birch", "White", "Smooth");
    forest.plantTree(110, 120, "Pine", "Dark Green", "Smooth");
    forest.plantTree(130, 140, "Oak", "Green", "Rough");
    
    cout << "\nDrawing all trees:" << endl;
    forest.draw();
    
    forest.printStats();
    
    return 0;
}
