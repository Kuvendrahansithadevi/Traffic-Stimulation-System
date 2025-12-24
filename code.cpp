#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

enum SignalState { RED, GREEN, YELLOW };

class Vehicle {
protected:
    int id;
    string type;
    int speed;
    int position;
    int destination;

public:
    Vehicle(int id, string type, int speed, int destination)
        : id(id), type(type), speed(speed), position(0), destination(destination) {}

    virtual void move(int signal) {
        if (signal == GREEN && position < destination)
            position += speed;
    }

    virtual bool isEmergency() {
        return false;
    }

    int getPosition() {
        return position;
    }

    string getType() {
        return type;
    }
};

class EmergencyVehicle : public Vehicle {
public:
    EmergencyVehicle(int id, int destination)
        : Vehicle(id, "Emergency", 3, destination) {}

    bool isEmergency() override {
        return true;
    }
};

class Road {
    int length;
    vector<Vehicle*> vehicles;

public:
    Road(int length) : length(length) {}

    void addVehicle(Vehicle* v) {
        vehicles.push_back(v);
    }

    int trafficDensity() {
        return vehicles.size();
    }

    vector<Vehicle*>& getVehicles() {
        return vehicles;
    }

    int getLength() {
        return length;
    }
};

class TrafficSignal {
    SignalState state;
    int timer;

public:
    TrafficSignal() {
        state = RED;
        timer = 5;
    }

    void update(bool emergency) {
        if (emergency) {
            state = GREEN;
            return;
        }

        timer--;
        if (timer == 0) {
            if (state == RED) {
                state = GREEN;
                timer = 5;
            } else if (state == GREEN) {
                state = YELLOW;
                timer = 2;
            } else {
                state = RED;
                timer = 5;
            }
        }
    }

    SignalState getState() {
        return state;
    }
};

class Intersection {
    TrafficSignal signal;

public:
    void control(Road& road) {
    bool emergencyPresent = false;

    for (Vehicle* v : road.getVehicles()) {
        if (v->isEmergency())
            emergencyPresent = true;
    }

    signal.update(emergencyPresent);

    for (Vehicle* v : road.getVehicles()) {
        v->move(signal.getState());
    }
}


    string signalState() {
        if (signal.getState() == RED) return "RED";
        if (signal.getState() == GREEN) return "GREEN";
        return "YELLOW";
    }
};

class CityMap {
    Road road;
    Intersection intersection;

public:
    CityMap() : road(100) {}

    void addVehicle(Vehicle* v) {
        road.addVehicle(v);
    }

    void simulate(int steps) {
        for (int i = 1; i <= steps; i++) {
            intersection.control(road);

            cout << "Step " << i << " | Signal: " << intersection.signalState() << endl;

            for (auto v : road.getVehicles()) {
                cout << v->getType() << " Position: " << v->getPosition() << endl;
            }

            cout << "--------------------------" << endl;
        }
    }
};

int main() {
    CityMap city;

    Vehicle* v1 = new Vehicle(1, "Car", 1, 50);
    Vehicle* v2 = new Vehicle(2, "Bus", 1, 60);
    Vehicle* v3 = new EmergencyVehicle(3, 80);

    city.addVehicle(v1);
    city.addVehicle(v2);
    city.addVehicle(v3);

    city.simulate(15);

    return 0;
}
