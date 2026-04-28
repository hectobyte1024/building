#ifndef REAL_TIME_MONITOR_H
#define REAL_TIME_MONITOR_H

#include <string>
#include <vector>
#include <deque>
#include <sstream>
#include <iomanip>
#include "Building.h"

struct MonitorMetric {
    std::string name;
    float current_value;
    float min_value;
    float max_value;
    float average_value;
    std::deque<float> history;
};

class RealTimeMonitor {
public:
    RealTimeMonitor(int history_size = 100);

    // Update monitoring data
    void update(const Building& building);

    // Display
    void printConsoleOverlay(const Building& building);
    void printDetailedMetrics() const;
    void printEnergyMetrics() const;
    void printSecurityMetrics() const;
    void printOccupancyMetrics() const;

    // Data access
    float getMetricValue(const std::string& metric_name) const;
    const std::deque<float>& getMetricHistory(const std::string& metric_name) const;

    // Status indicators
    void printBuildingStatus() const;
    void printFloorStatus(int floor_number) const;
    void printAlerts() const;

private:
    int history_size;
    std::vector<MonitorMetric> metrics;
    std::vector<std::string> active_alerts;
    float last_update_time;

    // Helper functions
    MonitorMetric* findMetric(const std::string& name);
    const MonitorMetric* findMetric(const std::string& name) const;
    void addMetric(const std::string& name, float value);
    void updateMetric(const std::string& name, float value);
    std::string getBar(float value, int width = 20);
    std::string formatValue(float value, const std::string& unit = "");
    void checkAlerts(const Building& building);
};

#endif // REAL_TIME_MONITOR_H
