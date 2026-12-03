#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Sensor {
private:
    int id;
    string name;
    double reading;

public:
    Sensor(int sensorId, string sensorName, double sensorReading) {
        id = sensorId;
        name = sensorName;
        reading = sensorReading;

        cout << "Sensor " << name << " created." << endl;
    }

    ~Sensor() {
        cout << "Sensor " << name << " destroyed." << endl;
    }

    void displayInfo() const {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Reading: " << reading << endl;
        cout << "-------------------" << endl;
    }
};

// Add a new sensor
void addSensor(vector<unique_ptr<Sensor>>& sensors,
               int id, string name, double reading) {

    auto sensor = make_unique<Sensor>(id, name, reading);

    sensors.push_back(move(sensor));
}

// Display all sensors
void displayAllSensors(const vector<unique_ptr<Sensor>>& sensors) {

    for (const auto& sensor : sensors) {
        sensor->displayInfo();
    }
}

int main() {

    vector<unique_ptr<Sensor>> sensors;

    addSensor(sensors, 1, "Temperature", 25.5);
    addSensor(sensors, 2, "Humidity", 60.2);
    addSensor(sensors, 3, "Pressure", 1013.2);

    cout << "\nAll Sensors:\n";

    displayAllSensors(sensors);

    return 0;
}