#ifndef SECURITY_SYSTEM_H
#define SECURITY_SYSTEM_H

#include <vector>
#include <string>
#include <chrono>

enum class SecurityLevel {
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

struct SecurityEvent {
    std::string event_type;
    std::string location;
    std::chrono::system_clock::time_point timestamp;
    SecurityLevel severity;
    std::string details;

    SecurityEvent(const std::string& type, const std::string& loc, 
                  SecurityLevel sev, const std::string& det)
        : event_type(type), location(loc), severity(sev), details(det) {
        timestamp = std::chrono::system_clock::now();
    }
};

class SecuritySystem {
private:
    SecurityLevel current_level;
    bool intrusion_detected;
    std::vector<SecurityEvent> event_log;
    std::vector<std::string> locked_zones;
    int camera_count;
    int motion_sensor_count;
    bool alarm_active;
    std::string access_log_file;

public:
    SecuritySystem();

    // Security level management
    void setSecurityLevel(SecurityLevel level) { current_level = level; }
    SecurityLevel getSecurityLevel() const { return current_level; }

    // Monitoring
    void detectIntrusion(const std::string& location, const std::string& details);
    void recordEvent(const SecurityEvent& event);
    bool isIntrusionDetected() const { return intrusion_detected; }

    // Access control
    void lockZone(const std::string& zone_id);
    void unlockZone(const std::string& zone_id);
    void lockAllZones();
    void unlockAllZones();
    bool isZoneLocked(const std::string& zone_id) const;

    // Alarm system
    void activateAlarm();
    void deactivateAlarm();
    bool isAlarmActive() const { return alarm_active; }

    // Sensors
    void addCamera() { camera_count++; }
    void addMotionSensor() { motion_sensor_count++; }
    int getCameraCount() const { return camera_count; }
    int getMotionSensorCount() const { return motion_sensor_count; }

    // Event logging
    const std::vector<SecurityEvent>& getEventLog() const { return event_log; }
    int getEventLogSize() const { return event_log.size(); }
    void clearEventLog();

    // Security breach response
    void respondToThreat();
    void notifyAuthorities();

    void printStatus() const;
};

#endif // SECURITY_SYSTEM_H
