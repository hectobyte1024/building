#ifndef FLOOR_H
#define FLOOR_H

#include "Room.h"
#include <vector>
#include <unordered_map>

class Floor {
private:
    int floor_number;
    std::string name;
    std::unordered_map<int, Room> rooms;
    int room_id_counter;
    float ambient_temperature;
    float floor_height;
    bool emergency_alert;
    std::vector<int> accessible_floors; // For stairs/elevators

public:
    Floor(int number, const std::string& name, float height = 3.5f);
    Floor() : floor_number(0), name(""), room_id_counter(0), ambient_temperature(20.0f),
              floor_height(3.5f), emergency_alert(false) {}

    // Getters
    int getFloorNumber() const { return floor_number; }
    const std::string& getName() const { return name; }
    float getAmbientTemperature() const { return ambient_temperature; }
    int getRoomCount() const { return rooms.size(); }
    bool isEmergencyActive() const { return emergency_alert; }

    // Room management
    void addRoom(const Room& room);
    Room* getRoom(int room_id);
    const Room* getRoom(int room_id) const;
    Room* getRoomByName(const std::string& name);
    const std::vector<int> getAllRoomIds() const;

    // Temperature control
    void setAmbientTemperature(float temp) { ambient_temperature = temp; }
    void updateTemperatures(float deltaTime);

    // Emergency systems
    void activateEmergencyAlert();
    void deactivateEmergencyAlert();
    void initiateEvacuation();

    // Queries
    int getTotalOccupants() const;
    float getTotalEnergyConsumption() const;
    std::vector<int> getOccupiedRooms() const;

    void printInfo() const;
};

#endif // FLOOR_H
