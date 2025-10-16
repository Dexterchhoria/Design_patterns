#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Product Interface
class Vehicle {
public:
    virtual ~Vehicle() = default;
    virtual void drive() const = 0;
    virtual string getType() const = 0;
};

// Concrete Products
class Car : public Vehicle {
public:
    void drive() const override {
        cout << "Driving a car on the road" << endl;
    }
    string getType() const override {
        return "Car";
    }
};

class Bike : public Vehicle {
public:
    void drive() const override {
        cout << "Riding a bike on the road" << endl;
    }
    string getType() const override {
        return "Bike";
    }
};

class Truck : public Vehicle {
public:
    void drive() const override {
        cout << "Driving a truck for heavy cargo" << endl;
    }
    string getType() const override {
        return "Truck";
    }
};

// Creator (Factory)
class VehicleFactory {
public:
    virtual ~VehicleFactory() = default;
    virtual unique_ptr<Vehicle> createVehicle() const = 0;
    
    void deliverVehicle() const {
        unique_ptr<Vehicle> vehicle = createVehicle();
        cout << "Factory: Created " << vehicle->getType() << endl;
        vehicle->drive();
    }
};

// Concrete Creators
class CarFactory : public VehicleFactory {
public:
    unique_ptr<Vehicle> createVehicle() const override {
        return make_unique<Car>();
    }
};

class BikeFactory : public VehicleFactory {
public:
    unique_ptr<Vehicle> createVehicle() const override {
        return make_unique<Bike>();
    }
};

class TruckFactory : public VehicleFactory {
public:
    unique_ptr<Vehicle> createVehicle() const override {
        return make_unique<Truck>();
    }
};

int main() {
    cout << "=== Factory Method Pattern ===" << endl << endl;
    
    cout << "Client: Using Car Factory" << endl;
    unique_ptr<VehicleFactory> carFactory = make_unique<CarFactory>();
    carFactory->deliverVehicle();
    
    cout << "\nClient: Using Bike Factory" << endl;
    unique_ptr<VehicleFactory> bikeFactory = make_unique<BikeFactory>();
    bikeFactory->deliverVehicle();
    
    cout << "\nClient: Using Truck Factory" << endl;
    unique_ptr<VehicleFactory> truckFactory = make_unique<TruckFactory>();
    truckFactory->deliverVehicle();
    
    return 0;
}
