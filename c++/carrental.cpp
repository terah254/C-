#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string make;
    string model;
    int year;

public:
    Vehicle(const string& make, const string& model, int year)
        : make(make), model(model), year(year) {}

    virtual ~Vehicle() {}

    virtual double calculateRentalCost(int days) const = 0;

    string getMake()  const { return make;  }
    string getModel() const { return model; }
    int    getYear()  const { return year;  }

    virtual void displayInfo() const {
        cout << year << " " << make << " " << model;
    }
};

class Car : public Vehicle {
private:
    int numDoors;
    double dailyRate;

public:
    Car(const string& make, const string& model, int year, int numDoors, double dailyRate)
        : Vehicle(make, model, year), numDoors(numDoors), dailyRate(dailyRate) {}

    ~Car() override {}

    double calculateRentalCost(int days) const override {
        return dailyRate * days;
    }

    int getNumDoors() const { return numDoors; }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << " | Type: Car | Doors: " << numDoors << " | Daily Rate: $" << dailyRate << "\n";
    }
};

class SUV : public Vehicle {
private:
    bool hasFourWheelDrive;
    int seatingCapacity;
    double dailyRate;

public:
    SUV(const string& make, const string& model, int year,
        bool hasFourWheelDrive, int seatingCapacity, double dailyRate)
        : Vehicle(make, model, year),
          hasFourWheelDrive(hasFourWheelDrive),
          seatingCapacity(seatingCapacity),
          dailyRate(dailyRate) {}

    ~SUV() override {}

    double calculateRentalCost(int days) const override {
        double surcharge = hasFourWheelDrive ? 15.0 : 0.0;
        return (dailyRate + surcharge) * days;
    }

    bool getHasFourWheelDrive() const { return hasFourWheelDrive; }
    int  getSeatingCapacity()   const { return seatingCapacity;   }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << " | Type: SUV | Seats: " << seatingCapacity
             << " | 4WD: " << (hasFourWheelDrive ? "Yes" : "No")
             << " | Daily Rate: $" << dailyRate << "\n";
    }
};

class Truck : public Vehicle {
private:
    double cargoCapacity;
    double dailyRate;

public:
    Truck(const string& make, const string& model, int year, double cargoCapacity, double dailyRate)
        : Vehicle(make, model, year), cargoCapacity(cargoCapacity), dailyRate(dailyRate) {}

    ~Truck() override {}

    double calculateRentalCost(int days) const override {
        return (dailyRate + cargoCapacity * 10.0) * days;
    }

    double getCargoCapacity() const { return cargoCapacity; }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << " | Type: Truck | Cargo: " << cargoCapacity << "t | Daily Rate: $" << dailyRate << "\n";
    }
};

int main() {
    const int rentalDays = 5;

    Vehicle* fleet[3];
    fleet[0] = new Car("Toyota", "Corolla", 2022, 4, 45.00);
    fleet[1] = new SUV("Ford", "Explorer", 2023, true, 7, 75.00);
    fleet[2] = new Truck("Isuzu", "D-Max", 2021, 2.5, 60.00);

    cout << "Fleet Details:\n";
    for (int i = 0; i < 3; i++)
        fleet[i]->displayInfo();

    cout << "\nRental Costs for " << rentalDays << " days:\n";
    for (int i = 0; i < 3; i++) {
        fleet[i]->displayInfo();
        cout << "  -> Total: $" << fleet[i]->calculateRentalCost(rentalDays) << "\n\n";
    }

    for (int i = 0; i < 3; i++)
        delete fleet[i];

    return 0;
}