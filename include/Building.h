#ifndef BUILDING_H
#define BUILDING_H

#include "Floor.h"
#include "Occupant.h"
#include "EnergySystem.h"
#include "SecuritySystem.h"
#include "HVACSystem.h"
#include "Vector3.h"
#include <unordered_map>
#include <vector>
#include <string>

enum class BuildingType {
    RESIDENTIAL,
    COMMERCIAL,
    MIXED_USE,
    OFFICE,
    HOSPITAL,
    SCHOOL
};

class Building {
private:
    std::string name;
    std::string address;
    BuildingType type;
    int total_floors;
    std::unordered_map<int, Floor> floors;
    std::unordered_map<int, Occupant> occupants;
    int occupant_id_counter;

    // Building systems
    EnergySystem energy_system;
    SecuritySystem security_system;
    HVACSystem hvac_system;

    // Building properties
    Vector3 dimensions;
    float total_area;
    int year_built;
    float total_energy_consumption;

    // Simulation
    float simulation_time;
    float simulation_speed; // multiplier

public:
    Building(const std::string& name, const std::string& address, 
             BuildingType type, int floors, const Vector3& dimensions);

    // Floor management
    void addFloor(const Floor& floor);
    Floor* getFloor(int floor_number);
    const Floor* getFloor(int floor_number) const;
    int getTotalFloors() const { return total_floors; }

    // Occupant management
    int addOccupant(const std::string& name, OccupantType type, 
                   const Vector3& position, float temp_pref = 22.0f);
    Occupant* getOccupant(int occupant_id);
    const Occupant* getOccupant(int occupant_id) const;
    void removeOccupant(int occupant_id);
    int getTotalOccupants() const { return occupants.size(); }

    // Building information
    const std::string& getName() const { return name; }
    const std::string& getAddress() const { return address; }
    BuildingType getType() const { return type; }
    float getTotalArea() const { return total_area; }

    // System access
    EnergySystem& getEnergySystem() { return energy_system; }
    SecuritySystem& getSecuritySystem() { return security_system; }
    HVACSystem& getHVACSystem() { return hvac_system; }

    const EnergySystem& getEnergySystem() const { return energy_system; }
    const SecuritySystem& getSecuritySystem() const { return security_system; }
    const HVACSystem& getHVACSystem() const { return hvac_system; }

    // Building operations
    void updateBuildingState(float deltaTime);
    void simulateOccupancy();
    void simulateEnvironment(float deltaTime);

    // Analytics and reporting
    float getAverageTemperature() const;
    int getAverageOccupancy() const;
    float getTotalEnergyUsage() const;
    float getEnergyEfficiency() const;

    // Simulation control
    void setSimulationSpeed(float speed) { simulation_speed = speed; }
    float getSimulationTime() const { return simulation_time; }
    void advanceSimulation(float deltaTime);

    // Emergency response
    void triggerEmergency(const std::string& type);
    void initiateEvacuation();

    void printBuildingStatus() const;
    void printDetailedReport() const;
};

#endif // BUILDING_H
