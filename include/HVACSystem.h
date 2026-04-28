#ifndef HVAC_SYSTEM_H
#define HVAC_SYSTEM_H

#include <vector>
#include <unordered_map>

enum class HVACMode {
    HEATING,
    COOLING,
    VENTILATION,
    OFF
};

struct HVACZone {
    int zone_id;
    HVACMode current_mode;
    float target_temperature;
    float current_temperature;
    float air_flow_rate; // m³/s
    float humidity_level;
    float energy_consumption; // watts
    bool is_active;

    HVACZone() : zone_id(-1), current_mode(HVACMode::OFF), 
                 target_temperature(22.0f), current_temperature(20.0f),
                 air_flow_rate(0), humidity_level(50.0f), 
                 energy_consumption(0), is_active(false) {}

    HVACZone(int id) : zone_id(id), current_mode(HVACMode::OFF), 
                       target_temperature(22.0f), current_temperature(20.0f),
                       air_flow_rate(0), humidity_level(50.0f), 
                       energy_consumption(0), is_active(false) {}
};

class HVACSystem {
private:
    std::unordered_map<int, HVACZone> zones;
    float efficiency;
    float total_energy_consumption;
    bool is_system_on;
    float outdoor_temperature;
    float outdoor_humidity;

public:
    HVACSystem(float eff = 0.85f);

    // Zone management
    void addZone(int zone_id);
    HVACZone* getZone(int zone_id);
    int getZoneCount() const { return zones.size(); }

    // Temperature control
    void setZoneTargetTemperature(int zone_id, float target);
    void setZoneMode(int zone_id, HVACMode mode);
    void activateZone(int zone_id);
    void deactivateZone(int zone_id);

    // System control
    void turnOn() { is_system_on = true; }
    void turnOff() { is_system_on = false; }
    bool isOn() const { return is_system_on; }

    // Environmental data
    void setOutdoorConditions(float temp, float humidity);
    float getOutdoorTemperature() const { return outdoor_temperature; }
    float getOutdoorHumidity() const { return outdoor_humidity; }

    // Energy management
    float getTotalEnergyConsumption() const { return total_energy_consumption; }
    void updateEnergyConsumption();
    float getEfficiency() const { return efficiency; }

    // Simulation
    void updateZones(float deltaTime);
    void regulateTemperature(int zone_id, float deltaTime);

    void printStatus() const;
};

#endif // HVAC_SYSTEM_H
