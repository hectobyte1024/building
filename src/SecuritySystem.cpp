#include "SecuritySystem.h"
#include <iostream>
#include <algorithm>

SecuritySystem::SecuritySystem()
    : current_level(SecurityLevel::MEDIUM), intrusion_detected(false),
      camera_count(0), motion_sensor_count(0), alarm_active(false) {}

void SecuritySystem::detectIntrusion(const std::string& location, const std::string& details) {
    intrusion_detected = true;
    current_level = SecurityLevel::CRITICAL;
    activateAlarm();

    SecurityEvent event("INTRUSION", location, SecurityLevel::CRITICAL, details);
    recordEvent(event);

    std::cout << "SECURITY ALERT: Intrusion detected at " << location << "\n";
    respondToThreat();
}

void SecuritySystem::recordEvent(const SecurityEvent& event) {
    event_log.push_back(event);
}

void SecuritySystem::lockZone(const std::string& zone_id) {
    if (std::find(locked_zones.begin(), locked_zones.end(), zone_id) == locked_zones.end()) {
        locked_zones.push_back(zone_id);
    }
}

void SecuritySystem::unlockZone(const std::string& zone_id) {
    auto it = std::find(locked_zones.begin(), locked_zones.end(), zone_id);
    if (it != locked_zones.end()) {
        locked_zones.erase(it);
    }
}

void SecuritySystem::lockAllZones() {
    locked_zones.clear();
    for (int i = 0; i < 10; i++) {
        lockZone("ZONE_" + std::to_string(i));
    }
}

void SecuritySystem::unlockAllZones() {
    locked_zones.clear();
}

bool SecuritySystem::isZoneLocked(const std::string& zone_id) const {
    return std::find(locked_zones.begin(), locked_zones.end(), zone_id) != locked_zones.end();
}

void SecuritySystem::activateAlarm() {
    alarm_active = true;
    std::cout << "ALARM ACTIVATED!\n";
}

void SecuritySystem::deactivateAlarm() {
    alarm_active = false;
    std::cout << "Alarm deactivated.\n";
}

void SecuritySystem::clearEventLog() {
    event_log.clear();
}

void SecuritySystem::respondToThreat() {
    std::cout << "Security protocol initiated: Locking all zones\n";
    lockAllZones();
    std::cout << "Notifying authorities...\n";
}

void SecuritySystem::notifyAuthorities() {
    std::cout << "Contacting authorities...\n";
}

void SecuritySystem::printStatus() const {
    std::cout << "=== Security System Status ===\n";
    std::cout << "Current Level: " << static_cast<int>(current_level) << "\n";
    std::cout << "Intrusion Detected: " << (intrusion_detected ? "Yes" : "No") << "\n";
    std::cout << "Alarm Active: " << (alarm_active ? "Yes" : "No") << "\n";
    std::cout << "Cameras: " << camera_count << "\n";
    std::cout << "Motion Sensors: " << motion_sensor_count << "\n";
    std::cout << "Locked Zones: " << locked_zones.size() << "\n";
    std::cout << "Recent Events: " << event_log.size() << "\n";
    std::cout << "---\n";
}
