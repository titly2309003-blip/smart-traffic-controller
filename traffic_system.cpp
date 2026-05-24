#include <iostream>
#include <string>
using namespace std;

class Road {
protected:
    string roadName;
    int vehicleCount;

public:

    // Constructor
    Road(string name, int vehicles) {
        roadName = name;
        vehicleCount = vehicles;
    }

    // Function Overloading
    void setTraffic(int vehicles) {
        vehicleCount = vehicles;
    }

    void setTraffic(int cars, int buses) {
        vehicleCount = cars + buses;
    }

    // Encapsulation
    int getTraffic() {
        return vehicleCount;
    }

    string getName() {
        return roadName;
    }

    // Polymorphism
    virtual int greenTime() {
        return vehicleCount * 2;
    }

    virtual int yellowTime() {
        return 5;
    }

    // Destructor
    virtual ~Road() {
        cout << "Road " << roadName
             << " removed from system.\n";
    }
};

// Inheritance
class EmergencyRoad : public Road {

public:

    EmergencyRoad(string name, int vehicles)
        : Road(name, vehicles) {}

    // Function Overriding
    int greenTime() override {
        return vehicleCount * 3 + 20;
    }

    int yellowTime() override {
        return 7;
    }
};

int main() {

    int a, b, c, d;

    cout << "SMART TRAFFIC CONTROLLER \n\n";

    cout << "Enter vehicles for Road A: ";
    cin >> a;

    cout << "Enter vehicles for Road B: ";
    cin >> b;

    cout << "Enter vehicles for Road C: ";
    cin >> c;

    cout << "Enter vehicles for Road D (Emergency): ";
    cin >> d;

    // Objects
    Road r1("A", a);
    Road r2("B", b);
    Road r3("C", c);
    EmergencyRoad r4("D", d);

    // Pointer Array
    Road* order[4];

    // Emergency road ALWAYS first
    order[0] = &r4;

    // Sort remaining roads
    if (a >= b && a >= c) {

        order[1] = &r1;

        if (b >= c) {
            order[2] = &r2;
            order[3] = &r3;
        }

        else {
            order[2] = &r3;
            order[3] = &r2;
        }
    }

    else if (b >= a && b >= c) {

        order[1] = &r2;

        if (a >= c) {
            order[2] = &r1;
            order[3] = &r3;
        }

        else {
            order[2] = &r3;
            order[3] = &r1;
        }
    }

    else {

        order[1] = &r3;

        if (a >= b) {
            order[2] = &r1;
            order[3] = &r2;
        }

        else {
            order[2] = &r2;
            order[3] = &r1;
        }
    }

    cout << "\nONE COMPLETE CYCLE \n";

for (int i = 0; i < 4; i++) {

    int green = order[i]->greenTime();
    int yellow = order[i]->yellowTime();

    cout << "\n Cycle "
         << i + 1
         << " \n";

    // GREEN SIGNAL
    for (int j = 0; j < 4; j++) {

        if (i == j) {

            cout << "Road "
                 << order[j]->getName()
                 << " : GREEN for "
                 << green << " sec\n";
        }

        else {

            cout << "Road "
                 << order[j]->getName()
                 << " : RED for "
                 << green << " sec\n";
        }
    }

    // YELLOW SIGNAL
    cout << "\n";

    for (int j = 0; j < 4; j++) {

        if (i == j) {

            cout << "Road "
                 << order[j]->getName()
                 << " : YELLOW for "
                 << yellow << " sec\n";
        }

        else {

            cout << "Road "
                 << order[j]->getName()
                 << " : RED for "
                 << yellow << " sec\n";
        }
    }
}
    cout << "\n SYSTEM SHUTDOWN \n";

    return 0;
}