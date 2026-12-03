
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <utility>

using namespace std;

class Sensor {
private:
    int id;
    string name;
    double reading;

public:
    Sensor(int sensorId, string sensorName, double sensorReading)
        : id(sensorId), name(std::move(sensorName)), reading(sensorReading) {
        cout << "Sensor " << name << " created." << endl;
    }

    ~Sensor() {
        cout << "Sensor " << name << " destroyed." << endl;
    }

    int getId() const {
        return id;
    }

    void displayInfo() const {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Reading: " << reading << endl;
        cout << "------------------------" << endl;
    }
};

// Add a new sensor
void addSensor(vector<unique_ptr<Sensor>>& sensors,
               int id, string name, double reading) {

    sensors.push_back(
        make_unique<Sensor>(id, std::move(name), reading)
    );
}

// Display all sensors
void displayAllSensors(const vector<unique_ptr<Sensor>>& sensors) {

    if (sensors.empty()) {
        cout << "No sensors available." << endl;
        return;
    }

    for (const auto& sensor : sensors) {
        sensor->displayInfo();
    }
}

// Delete sensor by ID
void deleteSensor(vector<unique_ptr<Sensor>>& sensors, int target) {

    for (auto it = sensors.begin(); it != sensors.end(); ++it) {

        if ((*it)->getId() == target) {
            sensors.erase(it);

            cout << "Sensor with ID " << target
                 << " deleted successfully." << endl;

            return;
        }
    }

    cout << "Sensor not found!" << endl;
}

int main() {

    vector<unique_ptr<Sensor>> sensors;

    // Add sensors
    addSensor(sensors, 1, "Temperature", 25.5);
    addSensor(sensors, 2, "Humidity", 60.2);
    addSensor(sensors, 3, "Pressure", 1013.2);

    // Display all sensors
    cout << "\n=== All Sensors ===" << endl;
    displayAllSensors(sensors);

    // Delete a sensor
    cout << "\n=== Delete Sensor ===" << endl;
    deleteSensor(sensors, 2);

    // Display sensors after deletion
    cout << "\n=== Sensors After Deletion ===" << endl;
    displayAllSensors(sensors);

    // Try deleting a non-existing sensor
    cout << "\n=== Delete Non-existing Sensor ===" << endl;
    deleteSensor(sensors, 10);

    cout << "\n=== Program Finished ===" << endl;

    return 0;
}
