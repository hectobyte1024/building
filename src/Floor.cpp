#include "Floor.h"
#include <iostream>
#include <algorithm>

Floor::Floor(int number, const std::string& name, float height)
    : floor_number(number), name(name), ambient_temperature(20.0f),
      floor_height(height), emergency_alert(false), room_id_counter(0) {}

void Floor::addRoom(const Room& room) {
    rooms[room.getId()] = room;
    room_id_counter = std::max(room_id_counter, room.getId() + 1);
}

Room* Floor::getRoom(int room_id) {
    auto it = rooms.find(room_id);
    if (it != rooms.end()) {
        return &it->second;
    }
    return nullptr;
}

const Room* Floor::getRoom(int room_id) const {
    auto it = rooms.find(room_id);
    if (it != rooms.end()) {
        return &it->second;
    }
    return nullptr;
}

Room* Floor::getRoomByName(const std::string& room_name) {
    for (auto& pair : rooms) {
        if (pair.second.getName() == room_name) {
            return &pair.second;
        }
    }
    return nullptr;
}

const std::vector<int> Floor::getAllRoomIds() const {
    std::vector<int> ids;
    for (const auto& pair : rooms) {
        ids.push_back(pair.first);
    }
    return ids;
}

void Floor::updateTemperatures(float deltaTime) {
    for (auto& pair : rooms) {
        Room& room = pair.second;
        room.updateEnvironment(deltaTime);
        room.updateAirQuality(deltaTime);
    }
}

void Floor::activateEmergencyAlert() {
    emergency_alert = true;
    for (auto& pair : rooms) {
        pair.second.lockDoor();
    }
    std::cout << "Emergency alert activated on floor " << floor_number << "\n";
}

void Floor::deactivateEmergencyAlert() {
    emergency_alert = false;
    for (auto& pair : rooms) {
        pair.second.unlockDoor();
    }
    std::cout << "Emergency alert deactivated on floor " << floor_number << "\n";
}

void Floor::initiateEvacuation() {
    activateEmergencyAlert();
    std::cout << "Evacuation initiated on floor " << floor_number << "\n";
}

int Floor::getTotalOccupants() const {
    int total = 0;
    for (const auto& pair : rooms) {
        total += pair.second.getOccupantCount();
    }
    return total;
}

float Floor::getTotalEnergyConsumption() const {
    float total = 0;
    for (const auto& pair : rooms) {
        total += pair.second.getEnergyConsumption();
    }
    return total;
}

std::vector<int> Floor::getOccupiedRooms() const {
    std::vector<int> occupied;
    for (const auto& pair : rooms) {
        if (pair.second.getOccupantCount() > 0) {
            occupied.push_back(pair.first);
        }
    }
    return occupied;
}

void Floor::printInfo() const {
    std::cout << "Floor " << floor_number << " (" << name << ")\n";
    std::cout << "Rooms: " << rooms.size() << "\n";
    std::cout << "Total Occupants: " << getTotalOccupants() << "\n";
    std::cout << "Ambient Temperature: " << ambient_temperature << "°C\n";
    std::cout << "Total Energy: " << getTotalEnergyConsumption() << " W\n";
    std::cout << "Emergency Alert: " << (emergency_alert ? "Active" : "Inactive") << "\n";
    std::cout << "---\n";
}
