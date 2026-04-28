#ifndef ROOM_H
#define ROOM_H

#include "Vector3.h"
#include "AABB.h"
#include "Occupant.h"
#include <vector>
#include <string>

enum class RoomType {
    BEDROOM,
    KITCHEN,
    BATHROOM,
    LIVING_ROOM,
    OFFICE,
    HALLWAY,
    STAIRWELL,
    ELEVATOR,
    STORAGE,
    UTILITY
};

class Room {
private:
    int id;
    std::string name;
    RoomType type;
    AABB bounds;
    float temperature;
    float humidity;
    float co2_level;
    float lighting_level; // 0-100
    bool lights_on;
    bool occupancy_sensor;
    std::vector<int> occupant_ids;
    int capacity;
    float energy_consumption; // watts
    bool has_hvac;
    bool has_security_camera;
    bool door_locked;

public:
    Room(int id, const std::string& name, RoomType type, 
         const AABB& bounds, int capacity = 10);
    Room() : id(0), name(""), type(RoomType::BEDROOM), bounds(AABB()),
             capacity(10), temperature(20.0f), humidity(50.0f),
             co2_level(400.0f), lighting_level(50.0f), lights_on(false),
             energy_consumption(0), has_hvac(true), has_security_camera(false),
             door_locked(false), occupancy_sensor(true) {}

    // Getters
    int getId() const { return id; }
    const std::string& getName() const { return name; }
    RoomType getType() const { return type; }
    const AABB& getBounds() const { return bounds; }
    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }
    float getCO2Level() const { return co2_level; }
    float getLightingLevel() const { return lighting_level; }
    bool areLightsOn() const { return lights_on; }
    int getOccupantCount() const { return occupant_ids.size(); }
    int getCapacity() const { return capacity; }
    float getEnergyConsumption() const { return energy_consumption; }
    bool isDoorLocked() const { return door_locked; }
    const std::vector<int>& getOccupants() const { return occupant_ids; }

    // Setters and controls
    void setTemperature(float temp) { temperature = temp; }
    void setHumidity(float hum) { humidity = hum; }
    void setCO2Level(float co2) { co2_level = co2; }
    void setLightingLevel(float level);
    void toggleLights();
    void lockDoor() { door_locked = true; }
    void unlockDoor() { door_locked = false; }
    void setHVAC(bool enabled) { has_hvac = enabled; }
    void setSecurityCamera(bool enabled) { has_security_camera = enabled; }

    // Occupancy management
    bool canAddOccupant() const { return occupant_ids.size() < capacity; }
    void addOccupant(int occupant_id);
    void removeOccupant(int occupant_id);
    bool hasOccupant(int occupant_id) const;

    // Environmental simulation
    void updateEnvironment(float deltaTime);
    void updateAirQuality(float deltaTime);
    void calculateEnergyConsumption();

    void printInfo() const;
};

#endif // ROOM_H
