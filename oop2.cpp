#include <iostream>
#include <vector>
using namespace std;

class Engine {
    int horsepower;

public:
    Engine(int hp) : horsepower(hp) {}

    void start() const {
        cout << "Engine With " << horsepower << "HP Started\n";
    }
};

class Vehicle {
protected:
    string brand;
    int speed;

public:
    static int vehicleCount;

    Vehicle(string b) : brand(b), speed(0) {
        vehicleCount++;
    }

    virtual ~Vehicle() {
        vehicleCount--;
    }

    virtual void move() const = 0;

    void accelerate(int amount) {
        speed += amount;
    }

    int getSpeed() const {
        return speed;
    }
};

int Vehicle::vehicleCount = 0;

class Car : public Vehicle {
    Engine engine;

public:
    Car(string brand, int hp)
        : Vehicle(brand), engine(hp) {}
    void move() const override {
        cout << brand << " car moving at " << speed << " km/h \n";
        engine.start();
    }
};

class Bike : public Vehicle {
public:
    Bike(string brand) : Vehicle(brand) {}

    void move() const override {
        cout << brand << " bike moving at " << speed << " km/h\n";
    }
};

int main() {
    vector<Vehicle*> vehicles;

    vehicles.push_back(new Car("Toyota", 150));
    vehicles.push_back(new Bike("Yamaha"));

    for (Vehicle* v : vehicles) {
        v->accelerate(40);
        v->move();
    }

    cout << "Total vehicles: " << Vehicle::vehicleCount << "\n";

    for (Vehicle* v : vehicles) {
        delete v;
    }

    cout << "Vehicles after cleanup: " << Vehicle::vehicleCount << "\n";
}