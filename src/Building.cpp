#include "Building.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

Building::Building(const std::string& name, const std::string& address,
                   BuildingType type, int floors, const Vector3& dimensions)
    : name(name), address(address), type(type), total_floors(floors),
      dimensions(dimensions), occupant_id_counter(0), simulation_time(0),
      simulation_speed(1.0f) {
    total_area = dimensions.x * dimensions.y * floors;
    year_built = 2024;
    total_energy_consumption = 0;

    // Initialize HVAC zones for each floor
    for (int i = 0; i < floors; i++) {
        hvac_system.addZone(i);
    }
}

void Building::addFloor(const Floor& floor) {
    floors[floor.getFloorNumber()] = floor;
}

Floor* Building::getFloor(int floor_number) {
    auto it = floors.find(floor_number);
    if (it != floors.end()) {
        return &it->second;
    }
    return nullptr;
}

const Floor* Building::getFloor(int floor_number) const {
    auto it = floors.find(floor_number);
    if (it != floors.end()) {
        return &it->second;
    }
    return nullptr;
}

int Building::addOccupant(const std::string& name, OccupantType type,
                          const Vector3& position, float temp_pref) {
    int id = occupant_id_counter++;
    occupants[id] = Occupant(id, name, type, position, temp_pref);
    return id;
}

Occupant* Building::getOccupant(int occupant_id) {
    auto it = occupants.find(occupant_id);
    if (it != occupants.end()) {
        return &it->second;
    }
    return nullptr;
}

const Occupant* Building::getOccupant(int occupant_id) const {
    auto it = occupants.find(occupant_id);
    if (it != occupants.end()) {
        return &it->second;
    }
    return nullptr;
}

void Building::removeOccupant(int occupant_id) {
    auto it = occupants.find(occupant_id);
    if (it != occupants.end()) {
        it->second.recordExit();
        occupants.erase(it);
    }
}

void Building::updateBuildingState(float deltaTime) {
    // Update each floor
    for (auto& pair : floors) {
        pair.second.updateTemperatures(deltaTime);
    }

    // Update HVAC system
    hvac_system.updateZones(deltaTime);

    // Update occupants
    for (auto& pair : occupants) {
        pair.second.updatePosition(deltaTime);
    }

    // Calculate total energy consumption
    total_energy_consumption = 0;
    for (const auto& pair : floors) {
        total_energy_consumption += pair.second.getTotalEnergyConsumption();
    }
    total_energy_consumption += hvac_system.getTotalEnergyConsumption();

    // Update energy system
    energy_system.updateGeneration();
    energy_system.updateConsumption(total_energy_consumption);
}

void Building::simulateOccupancy() {
    // Simulate occupancy patterns
    for (auto& pair : occupants) {
        Occupant& occupant = pair.second;
        // Random movement simulation would go here
    }
}

void Building::simulateEnvironment(float deltaTime) {
    updateBuildingState(deltaTime);
}

void Building::advanceSimulation(float deltaTime) {
    simulation_time += deltaTime * simulation_speed;
    simulateEnvironment(deltaTime);
    simulateOccupancy();
}

float Building::getAverageTemperature() const {
    float total_temp = 0;
    int room_count = 0;

    for (const auto& pair : floors) {
        const Floor& floor = pair.second;
        for (int room_id : floor.getAllRoomIds()) {
            const Room* room = floor.getRoom(room_id);
            if (room) {
                total_temp += room->getTemperature();
                room_count++;
            }
        }
    }

    return room_count > 0 ? total_temp / room_count : 0;
}

int Building::getAverageOccupancy() const {
    int total_occupants = 0;
    int floor_count = floors.size();

    for (const auto& pair : floors) {
        total_occupants += pair.second.getTotalOccupants();
    }

    return floor_count > 0 ? total_occupants / floor_count : 0;
}

float Building::getTotalEnergyUsage() const {
    return energy_system.getTotalConsumption();
}

float Building::getEnergyEfficiency() const {
    return energy_system.getEfficiency();
}

void Building::triggerEmergency(const std::string& type) {
    std::cout << "\n*** EMERGENCY TRIGGERED: " << type << " ***\n\n";
    security_system.detectIntrusion("Building-Wide", type);
    for (auto& pair : floors) {
        pair.second.activateEmergencyAlert();
    }
}

void Building::initiateEvacuation() {
    std::cout << "\n*** EVACUATION INITIATED ***\n\n";
    for (auto& pair : floors) {
        pair.second.initiateEvacuation();
    }
}

void Building::printBuildingStatus() const {
    std::cout << "\n========================================\n";
    std::cout << "Building: " << name << "\n";
    std::cout << "Address: " << address << "\n";
    std::cout << "Type: " << static_cast<int>(type) << "\n";
    std::cout << "Floors: " << total_floors << "\n";
    std::cout << "Total Area: " << total_area << " m²\n";
    std::cout << "========================================\n";

    std::cout << "\nCurrent Status:\n";
    std::cout << "Simulation Time: " << std::fixed << std::setprecision(2) << simulation_time << " seconds\n";
    std::cout << "Total Occupants: " << getTotalOccupants() << "\n";
    std::cout << "Average Temperature: " << std::fixed << std::setprecision(2) << getAverageTemperature() << "°C\n";
    std::cout << "Total Energy Consumption: " << std::fixed << std::setprecision(2) << total_energy_consumption << " W\n";
    std::cout << "Energy Efficiency: " << std::fixed << std::setprecision(2) << getEnergyEfficiency() << "%\n";
    std::cout << "========================================\n\n";
}

void Building::printDetailedReport() const {
    printBuildingStatus();

    std::cout << "Floor Details:\n";
    std::cout << "---\n";
    for (const auto& pair : floors) {
        pair.second.printInfo();
    }

    energy_system.printStatus();
    security_system.printStatus();
    hvac_system.printStatus();
}
