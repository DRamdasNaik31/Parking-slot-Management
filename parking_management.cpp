#include <iostream>
#include <map>
#include <string>
#include <ctime>
using namespace std;

// ---------------- Abstraction ----------------
// Vehicle is an abstract class because it has a pure virtual function.
// We can never create an object of Vehicle directly.
class Vehicle {
protected:
    string vehicleNumber;
    string vehicleType;

public:
    Vehicle(string number, string type) {
        vehicleNumber = number;
        vehicleType = type;
    }

    // Pure virtual function -> makes this class abstract
    virtual double calculateFee(int hours) = 0;

    virtual void display() {
        cout << "Vehicle Number: " << vehicleNumber << ", Type: " << vehicleType << endl;
    }

    string getNumber() { return vehicleNumber; }

    virtual ~Vehicle() {}
};

// ---------------- Inheritance + Polymorphism ----------------
// Car and Bike inherit from Vehicle and give their own version of calculateFee()
class Car : public Vehicle {
public:
    Car(string number) : Vehicle(number, "Car") {}

    double calculateFee(int hours) override {
        return hours * 20; // Rs 20 per hour
    }
};

class Bike : public Vehicle {
public:
    Bike(string number) : Vehicle(number, "Bike") {}

    double calculateFee(int hours) override {
        return hours * 10; // Rs 10 per hour
    }
};

// ---------------- Parking Slot ----------------
class ParkingSlot {
public:
    int slotNumber;
    bool isEmpty;
    Vehicle* parkedVehicle;
    time_t entryTime;

    ParkingSlot() {
        slotNumber = 0;
        isEmpty = true;
        parkedVehicle = nullptr;
    }
};

// ---------------- Parking Lot (manages everything) ----------------
class ParkingLot {
private:
    map<int, ParkingSlot> slots;       // STL map: slot number -> ParkingSlot info
    map<string, int> numberToSlot;     // STL map: vehicle number -> slot number
    int totalSlots;

public:
    ParkingLot(int n) {
        totalSlots = n;
        for (int i = 1; i <= n; i++) {
            ParkingSlot slot;
            slot.slotNumber = i;
            slots[i] = slot;
        }
    }

    bool parkVehicle(Vehicle* v) {
        for (auto &entry : slots) {
            if (entry.second.isEmpty) {
                entry.second.isEmpty = false;
                entry.second.parkedVehicle = v;
                entry.second.entryTime = time(0);
                numberToSlot[v->getNumber()] = entry.first; // remember which slot this vehicle is in
                cout << "Vehicle " << v->getNumber() << " parked at slot " << entry.first << endl;
                return true;
            }
        }
        cout << "Slots not available!" << endl;
        return false;
    }

    void removeVehicle(string vehicleNumber) {
        // Look up which slot this vehicle number is parked in
        if (numberToSlot.find(vehicleNumber) == numberToSlot.end()) {
            cout << "Vehicle not found!" << endl;
            return;
        }

        int slotNumber = numberToSlot[vehicleNumber];
        ParkingSlot &slot = slots[slotNumber];

        time_t exitTime = time(0);
        int hoursParked = (int)(difftime(exitTime, slot.entryTime) / 3600);
        if (hoursParked == 0) hoursParked = 1; // minimum 1 hour billing

        // Polymorphism in action: calculateFee() behaves differently
        // depending on whether the object is a Car or a Bike.
        double fee = slot.parkedVehicle->calculateFee(hoursParked);

        cout << "Vehicle " << slot.parkedVehicle->getNumber()
             << " removed from slot " << slotNumber << endl;
        cout << "Total Hours: " << hoursParked << ", Fee: Rs " << fee << endl;

        delete slot.parkedVehicle;
        slot.parkedVehicle = nullptr;
        slot.isEmpty = true;

        numberToSlot.erase(vehicleNumber); // this vehicle is no longer in the lot
    }

    void displayStatus() {
        cout << "\n---- Parking Lot Status ----\n";
        for (auto &entry : slots) {
            cout << "Slot " << entry.first << ": ";
            if (entry.second.isEmpty) {
                cout << "Empty" << endl;
            } else {
                cout << "Occupied by ";
                entry.second.parkedVehicle->display();
            }
        }
        cout << "----------------------------\n";
    }
};

int main() {
    int n;
    cout << "Enter total number of parking slots: ";
    cin >> n;
    ParkingLot lot(n);

    int choice;
    do {
        cout << "\n1. Park Vehicle\n2. Remove Vehicle\n3. Display Status\n4. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            int type;
            string number;
            cout << "Enter vehicle number: ";
            cin >> number;
            cout << "Enter vehicle type (1-Car, 2-Bike): ";
            cin >> type;

            Vehicle* v;
            if (type == 1) v = new Car(number);
            else v = new Bike(number);

            bool parked = lot.parkVehicle(v);
            if (!parked) {
                delete v; // slot wasn't available, so free the memory we allocated
            }
        }
        else if (choice == 2) {
            string vehicleNumber;
            cout << "Enter vehicle number to remove: ";
            cin >> vehicleNumber;
            lot.removeVehicle(vehicleNumber);
        }
        else if (choice == 3) {
            lot.displayStatus();
        }

    } while (choice != 4);

    cout << "Thank you!" << endl;
    return 0;
}