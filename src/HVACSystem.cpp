#include "HVACSystem.h"
#include <iostream>
#include <algorithm>

HVACSystem::HVACSystem(float eff)
    : efficiency(eff), total_energy_consumption(0), is_system_on(true),
      outdoor_temperature(15.0f), outdoor_humidity(60.0f) {}

void HVACSystem::addZone(int zone_id) {
    zones[zone_id] = HVACZone(zone_id);
}

HVACZone* HVACSystem::getZone(int zone_id) {
    auto it = zones.find(zone_id);
    if (it != zones.end()) {
        return &it->second;
    }
    return nullptr;
}

void HVACSystem::setZoneTargetTemperature(int zone_id, float target) {
    HVACZone* zone = getZone(zone_id);
    if (zone) {
        zone->target_temperature = target;
    }
}

void HVACSystem::setZoneMode(int zone_id, HVACMode mode) {
    HVACZone* zone = getZone(zone_id);
    if (zone) {
        zone->current_mode = mode;
    }
}

void HVACSystem::activateZone(int zone_id) {
    HVACZone* zone = getZone(zone_id);
    if (zone) {
        zone->is_active = true;
    }
}

void HVACSystem::deactivateZone(int zone_id) {
    HVACZone* zone = getZone(zone_id);
    if (zone) {
        zone->is_active = false;
    }
}

void HVACSystem::setOutdoorConditions(float temp, float humidity) {
    outdoor_temperature = temp;
    outdoor_humidity = humidity;
}

void HVACSystem::updateEnergyConsumption() {
    total_energy_consumption = 0;
    for (auto& pair : zones) {
        HVACZone& zone = pair.second;
        if (zone.is_active) {
            zone.energy_consumption = (std::abs(zone.target_temperature - zone.current_temperature) / 10.0f) * 200.0f;
        } else {
            zone.energy_consumption = 0;
        }
        total_energy_consumption += zone.energy_consumption;
    }
}

void HVACSystem::updateZones(float deltaTime) {
    for (auto& pair : zones) {
        HVACZone& zone = pair.second;
        if (zone.is_active) {
            regulateTemperature(zone.zone_id, deltaTime);
        }
    }
    updateEnergyConsumption();
}

void HVACSystem::regulateTemperature(int zone_id, float deltaTime) {
    HVACZone* zone = getZone(zone_id);
    if (!zone || !is_system_on) return;

    float temp_diff = zone->target_temperature - zone->current_temperature;

    if (temp_diff > 0.1f) {
        zone->current_mode = HVACMode::HEATING;
        zone->current_temperature += 0.5f * deltaTime; // Heat rate
    } else if (temp_diff < -0.1f) {
        zone->current_mode = HVACMode::COOLING;
        zone->current_temperature -= 0.5f * deltaTime; // Cool rate
    } else {
        zone->current_mode = HVACMode::VENTILATION;
    }

    // Approach target temperature
    zone->current_temperature += (zone->target_temperature - zone->current_temperature) * 0.1f * deltaTime;
}

void HVACSystem::printStatus() const {
    std::cout << "=== HVAC System Status ===\n";
    std::cout << "System: " << (is_system_on ? "ON" : "OFF") << "\n";
    std::cout << "Total Zones: " << zones.size() << "\n";
    std::cout << "Total Energy: " << total_energy_consumption << " W\n";
    std::cout << "Efficiency: " << efficiency * 100.0f << "%\n";
    std::cout << "Outdoor Temp: " << outdoor_temperature << "°C\n";
    std::cout << "Outdoor Humidity: " << outdoor_humidity << "%\n";
    std::cout << "---\n";
}
