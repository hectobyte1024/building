#include "Room.h"
#include <iostream>
#include <algorithm>

Room::Room(int id, const std::string& name, RoomType type,
           const AABB& bounds, int capacity)
    : id(id), name(name), type(type), bounds(bounds), capacity(capacity),
      temperature(20.0f), humidity(50.0f), co2_level(400.0f),
      lighting_level(50.0f), lights_on(false), energy_consumption(0),
      has_hvac(true), has_security_camera(false), door_locked(false),
      occupancy_sensor(true) {}

void Room::setLightingLevel(float level) {
    lighting_level = std::max(0.0f, std::min(100.0f, level));
    calculateEnergyConsumption();
}

void Room::toggleLights() {
    lights_on = !lights_on;
    if (lights_on) {
        setLightingLevel(80.0f);
    } else {
        setLightingLevel(0.0f);
    }
}

void Room::addOccupant(int occupant_id) {
    if (std::find(occupant_ids.begin(), occupant_ids.end(), occupant_id) == occupant_ids.end()) {
        occupant_ids.push_back(occupant_id);
    }
}

void Room::removeOccupant(int occupant_id) {
    auto it = std::find(occupant_ids.begin(), occupant_ids.end(), occupant_id);
    if (it != occupant_ids.end()) {
        occupant_ids.erase(it);
    }
}

bool Room::hasOccupant(int occupant_id) const {
    return std::find(occupant_ids.begin(), occupant_ids.end(), occupant_id) != occupant_ids.end();
}

void Room::updateEnvironment(float deltaTime) {
    // Simulate temperature change based on HVAC and occupancy
    if (has_hvac && !occupant_ids.empty()) {
        temperature += (22.0f - temperature) * 0.1f * deltaTime;
    } else if (!occupant_ids.empty()) {
        temperature += 0.05f * deltaTime; // Passive heating from occupants
    }

    // CO2 increases with occupancy
    float co2_increase = occupant_ids.size() * 10.0f * deltaTime;
    co2_level += co2_increase;

    // Ventilation reduces CO2
    if (has_hvac) {
        co2_level *= (1.0f - 0.15f * deltaTime);
    }
    co2_level = std::max(400.0f, co2_level);

    calculateEnergyConsumption();
}

void Room::updateAirQuality(float deltaTime) {
    // Simulate air quality degradation
    if (!occupant_ids.empty()) {
        humidity += (60.0f - humidity) * 0.05f * deltaTime;
    }
}

void Room::calculateEnergyConsumption() {
    energy_consumption = 0;

    // Lighting energy
    if (lights_on) {
        energy_consumption += (lighting_level / 100.0f) * 100.0f; // 100W max for lighting
    }

    // HVAC energy
    if (has_hvac) {
        energy_consumption += 50.0f; // Base HVAC power
    }

    // Security camera
    if (has_security_camera) {
        energy_consumption += 20.0f;
    }

    // Per-occupant load
    energy_consumption += occupant_ids.size() * 30.0f;
}

void Room::printInfo() const {
    std::cout << "Room: " << name << " (ID: " << id << ")\n";
    std::cout << "Type: " << static_cast<int>(type) << "\n";
    std::cout << "Occupants: " << occupant_ids.size() << "/" << capacity << "\n";
    std::cout << "Temperature: " << temperature << "°C\n";
    std::cout << "Humidity: " << humidity << "%\n";
    std::cout << "CO2 Level: " << co2_level << " ppm\n";
    std::cout << "Lighting: " << lighting_level << "%\n";
    std::cout << "Energy: " << energy_consumption << " W\n";
    std::cout << "Door Locked: " << (door_locked ? "Yes" : "No") << "\n";
    std::cout << "---\n";
}
