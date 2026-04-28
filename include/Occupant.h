#ifndef OCCUPANT_H
#define OCCUPANT_H

#include "Vector3.h"
#include <string>
#include <chrono>

enum class OccupantType {
    RESIDENT,
    VISITOR,
    STAFF,
    MAINTENANCE,
    SECURITY
};

class Occupant {
private:
    int id;
    std::string name;
    OccupantType type;
    Vector3 position;
    int floorNumber;
    int roomId;
    float temperature_preference; // Celsius
    bool is_moving;
    Vector3 destination;
    float movement_speed;
    std::chrono::system_clock::time_point entry_time;
    std::chrono::system_clock::time_point exit_time;

public:
    Occupant(int id, const std::string& name, OccupantType type, 
             const Vector3& position, float temp_pref = 22.0f);
    Occupant() : id(0), name(""), type(OccupantType::RESIDENT), position(Vector3()),
                 floorNumber(0), roomId(-1), temperature_preference(22.0f),
                 is_moving(false), movement_speed(2.0f) {
        recordEntry();
    }

    // Getters
    int getId() const { return id; }
    const std::string& getName() const { return name; }
    OccupantType getType() const { return type; }
    const Vector3& getPosition() const { return position; }
    int getFloorNumber() const { return floorNumber; }
    int getRoomId() const { return roomId; }
    float getTemperaturePreference() const { return temperature_preference; }
    bool isMoving() const { return is_moving; }

    // Setters
    void setPosition(const Vector3& pos) { position = pos; }
    void setFloor(int floor) { floorNumber = floor; }
    void setRoom(int room) { roomId = room; }
    void setTemperaturePreference(float temp) { temperature_preference = temp; }

    // Movement
    void moveToDestination(const Vector3& dest);
    void updatePosition(float deltaTime);
    void stopMovement() { is_moving = false; }

    // Time tracking
    void recordEntry();
    void recordExit();
    double getTotalStayTime() const;
};

#endif // OCCUPANT_H
