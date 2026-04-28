#include "EnergySystem.h"
#include <iostream>
#include <numeric>
#include <algorithm>

EnergySystem::EnergySystem(float battery_cap)
    : total_consumption(0), total_generated(0), battery_capacity(battery_cap),
      battery_level(battery_cap * 0.8f), peak_consumption(0),
      average_consumption(0) {}

void EnergySystem::addEnergySource(const EnergySource& source) {
    energy_sources.push_back(source);
}

void EnergySystem::setSourceOutput(int source_id, float output) {
    if (source_id >= 0 && source_id < energy_sources.size()) {
        energy_sources[source_id].current_output = output;
    }
}

void EnergySystem::activateSource(int source_id) {
    if (source_id >= 0 && source_id < energy_sources.size()) {
        energy_sources[source_id].is_active = true;
    }
}

void EnergySystem::deactivateSource(int source_id) {
    if (source_id >= 0 && source_id < energy_sources.size()) {
        energy_sources[source_id].is_active = false;
        energy_sources[source_id].current_output = 0;
    }
}

void EnergySystem::updateConsumption(float consumption) {
    total_consumption = consumption;
    peak_consumption = std::max(peak_consumption, total_consumption);

    // Balance energy with battery
    if (total_generated < total_consumption) {
        float deficit = total_consumption - total_generated;
        if (battery_level >= deficit) {
            dischargeBattery(deficit);
        }
    } else {
        float surplus = total_generated - total_consumption;
        chargeBattery(surplus);
    }
}

void EnergySystem::updateGeneration() {
    total_generated = 0;
    for (const auto& source : energy_sources) {
        if (source.is_active) {
            total_generated += source.current_output * source.efficiency;
        }
    }
}

void EnergySystem::chargeBattery(float amount) {
    battery_level = std::min(battery_level + amount, battery_capacity);
}

void EnergySystem::dischargeBattery(float amount) {
    battery_level = std::max(battery_level - amount, 0.0f);
}

void EnergySystem::calculateAverageConsumption() {
    if (!consumption_history.empty()) {
        average_consumption = std::accumulate(consumption_history.begin(),
                                             consumption_history.end(), 0.0f) /
                             consumption_history.size();
    }
    consumption_history.push_back(total_consumption);
    if (consumption_history.size() > 24) { // Keep last 24 hours
        consumption_history.erase(consumption_history.begin());
    }
}

float EnergySystem::getEfficiency() const {
    if (total_generated == 0) return 0;
    return (total_consumption / total_generated) * 100.0f;
}

void EnergySystem::printStatus() const {
    std::cout << "=== Energy System Status ===\n";
    std::cout << "Total Generation: " << total_generated << " kW\n";
    std::cout << "Total Consumption: " << total_consumption << " kW\n";
    std::cout << "Peak Consumption: " << peak_consumption << " kW\n";
    std::cout << "Average Consumption: " << average_consumption << " kW\n";
    std::cout << "Battery Level: " << battery_level << "/" << battery_capacity << " kWh ("
              << getBatteryPercentage() << "%)\n";
    std::cout << "System Efficiency: " << getEfficiency() << "%\n";
    std::cout << "Active Sources: " << energy_sources.size() << "\n";
    std::cout << "---\n";
}
