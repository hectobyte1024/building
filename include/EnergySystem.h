#ifndef ENERGY_SYSTEM_H
#define ENERGY_SYSTEM_H

#include <vector>
#include <unordered_map>

enum class EnergySourceType {
    GRID,
    SOLAR,
    WIND,
    BATTERY,
    BACKUP_GENERATOR
};

struct EnergySource {
    EnergySourceType type;
    float capacity;      // kWh
    float current_output; // kW
    float efficiency;    // 0-1
    bool is_active;

    EnergySource(EnergySourceType t, float cap, float eff = 0.9f)
        : type(t), capacity(cap), current_output(0), efficiency(eff), is_active(true) {}
};

class EnergySystem {
private:
    std::vector<EnergySource> energy_sources;
    float total_consumption; // kW
    float total_generated;   // kW
    float battery_level;     // kWh
    float battery_capacity;  // kWh
    float peak_consumption;
    float average_consumption;
    std::vector<float> consumption_history; // hourly data

public:
    EnergySystem(float battery_cap = 1000.0f);

    // Energy source management
    void addEnergySource(const EnergySource& source);
    void setSourceOutput(int source_id, float output);
    void activateSource(int source_id);
    void deactivateSource(int source_id);

    // Energy monitoring
    void updateConsumption(float consumption);
    void updateGeneration();
    float getTotalConsumption() const { return total_consumption; }
    float getTotalGenerated() const { return total_generated; }
    float getBatteryLevel() const { return battery_level; }
    float getBatteryPercentage() const { return (battery_level / battery_capacity) * 100.0f; }

    // Power management
    void chargeBattery(float amount);
    void dischargeBattery(float amount);
    bool isBatteryLow() const { return battery_level < battery_capacity * 0.2f; }

    // Analytics
    float getPeakConsumption() const { return peak_consumption; }
    float getAverageConsumption() const { return average_consumption; }
    void calculateAverageConsumption();
    float getEfficiency() const;

    void printStatus() const;
};

#endif // ENERGY_SYSTEM_H
