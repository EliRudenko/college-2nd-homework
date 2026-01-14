#include <iostream>
#include <string>

using namespace std;

// Базовый класс Transport
class Transport {
    string name;
    int year;
    int maxSpeed;
    double weight;
    int passengers;
public:
    Transport() : name(""), year(0), maxSpeed(0), weight(0.0), passengers(0) {}
    Transport(const string& n, int y, int speed, double w, int p)
        : name(n), year(y), maxSpeed(speed), weight(w), passengers(p) {}

    string GetName() const { return name; }
    int GetYear() const { return year; }
    int GetMaxSpeed() const { return maxSpeed; }
    double GetWeight() const { return weight; }
    int GetPassengers() const { return passengers; }

    void SetName(const string& value) { name = value; }
    void SetYear(int value) { year = value; }
    void SetMaxSpeed(int value) { maxSpeed = value; }
    void SetWeight(double value) { weight = value; }
    void SetPassengers(int value) { passengers = value; }

    virtual void Print() const {
        cout << "Name: " << name << "\nYear: " << year << "\nMax speed: " << maxSpeed;
        cout << "\nWeight: " << weight << "\nPassengers: " << passengers << endl;
    }
};

// Грузовик
class Truck : public Transport {
    double wheelSize;
    double engineVolume;
public:
    Truck() : Transport(), wheelSize(0.0), engineVolume(0.0) {}
    Truck(const string& n, int y, int speed, double w, int p, double wheel, double engine)
        : Transport(n, y, speed, w, p), wheelSize(wheel), engineVolume(engine) {}

    void Print() const override {
        Transport::Print();
        cout << "Wheel size: " << wheelSize << "\nEngine volume: " << engineVolume << endl;
    }
};

// Самолет
class Plane : public Transport {
    double wingSpan;
    double enginePower;
public:
    Plane() : Transport(), wingSpan(0.0), enginePower(0.0) {}
    Plane(const string& n, int y, int speed, double w, int p, double wing, double power)
        : Transport(n, y, speed, w, p), wingSpan(wing), enginePower(power) {}

    void Print() const override {
        Transport::Print();
        cout << "Wing span: " << wingSpan << "\nEngine power: " << enginePower << endl;
    }
};

// Судно
class Ship : public Transport {
    double length;
    int propellers;
    double waterline;
public:
    Ship() : Transport(), length(0.0), propellers(0), waterline(0.0) {}
    Ship(const string& n, int y, int speed, double w, int p, double len, int props, double water)
        : Transport(n, y, speed, w, p), length(len), propellers(props), waterline(water) {}

    void Print() const override {
        Transport::Print();
        cout << "Length: " << length << "\nPropellers: " << propellers;
        cout << "\nWaterline: " << waterline << endl;
    }
};

int main() {
    // Примеры объектов
    Truck truck("Volvo", 2018, 120, 8000.0, 2, 1.1, 12.0);
    Plane plane("Boeing", 2010, 900, 80000.0, 180, 60.0, 20000.0);
    Ship ship("Ferry", 2005, 40, 500000.0, 300, 120.0, 2, 8.0);

    cout << "Truck:" << endl;
    truck.Print();
    cout << "\nPlane:" << endl;
    plane.Print();
    cout << "\nShip:" << endl;
    ship.Print();

    return 0;
}
