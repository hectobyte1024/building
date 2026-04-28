#include "Occupant.h"
#include <iostream>

Occupant::Occupant(int id, const std::string& name, OccupantType type,
                   const Vector3& position, float temp_pref)
    : id(id), name(name), type(type), position(position),
      temperature_preference(temp_pref), is_moving(false),
      movement_speed(2.0f), floorNumber(0), roomId(-1) {
    recordEntry();
}

void Occupant::moveToDestination(const Vector3& dest) {
    destination = dest;
    is_moving = true;
}

void Occupant::updatePosition(float deltaTime) {
    if (!is_moving) return;

    Vector3 direction = (destination - position).normalize();
    float distance = position.distance(destination);
    float movement_distance = movement_speed * deltaTime;

    if (movement_distance >= distance) {
        position = destination;
        is_moving = false;
    } else {
        position = position + direction * movement_distance;
    }
}

void Occupant::recordEntry() {
    entry_time = std::chrono::system_clock::now();
}

void Occupant::recordExit() {
    exit_time = std::chrono::system_clock::now();
}

double Occupant::getTotalStayTime() const {
    std::chrono::duration<double> elapsed = exit_time - entry_time;
    return elapsed.count();
}
