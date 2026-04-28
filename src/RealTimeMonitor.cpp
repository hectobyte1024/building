#include "RealTimeMonitor.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

RealTimeMonitor::RealTimeMonitor(int history_size)
    : history_size(history_size), last_update_time(0) {}

void RealTimeMonitor::update(const Building& building) {
    // Update all metrics
    addMetric("simulation_time", building.getSimulationTime());
    addMetric("total_occupants", building.getTotalOccupants());
    addMetric("average_temperature", building.getAverageTemperature());
    addMetric("total_energy_consumption", building.getTotalEnergyUsage());
    addMetric("battery_percentage", building.getEnergySystem().getBatteryPercentage());
    addMetric("security_level", static_cast<float>(building.getSecuritySystem().getSecurityLevel()));
    
    checkAlerts(building);
}

void RealTimeMonitor::printConsoleOverlay(const Building& building) {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  BUILDING SIMULATION - REAL-TIME MONITOR                   ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    
    std::cout << "║ Building: " << std::left << std::setw(48) << building.getName() << "║\n";
    std::cout << "║ Time: " << std::left << std::setw(52) << formatValue(building.getSimulationTime(), "s") << "║\n";
    
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    std::cout << "║ OCCUPANCY                                                  ║\n";
    std::cout << "║   Occupants: " << std::left << std::setw(46) << building.getTotalOccupants() << "║\n";
    
    std::cout << "║ ENVIRONMENTAL                                              ║\n";
    std::cout << "║   Avg Temperature: " << std::left << std::setw(40)
              << formatValue(building.getAverageTemperature(), "°C") << "║\n";
    
    std::cout << "║ ENERGY                                                     ║\n";
    std::cout << "║   Consumption: " << std::left << std::setw(44)
              << formatValue(building.getTotalEnergyUsage(), "W") << "║\n";
    std::cout << "║   Battery: " << getBar(building.getEnergySystem().getBatteryPercentage() / 100.0f, 40)
              << " " << std::setw(3) << static_cast<int>(building.getEnergySystem().getBatteryPercentage()) << "%║\n";
    
    std::cout << "║ SECURITY                                                   ║\n";
    std::string alarm_status = building.getSecuritySystem().isAlarmActive() ? "ACTIVE" : "Inactive";
    std::cout << "║   Alarm: " << std::left << std::setw(49) << alarm_status << "║\n";
    
    if (!active_alerts.empty()) {
        std::cout << "╠════════════════════════════════════════════════════════════╣\n";
        std::cout << "║ ALERTS                                                     ║\n";
        for (const auto& alert : active_alerts) {
            std::cout << "║ ⚠ " << std::left << std::setw(58) << alert << "║\n";
        }
    }
    
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
}

void RealTimeMonitor::printDetailedMetrics() const {
    std::cout << "\n=== DETAILED METRICS ===\n";
    for (const auto& metric : metrics) {
        std::cout << metric.name << ":\n";
        std::cout << "  Current: " << std::fixed << std::setprecision(2) << metric.current_value << "\n";
        std::cout << "  Min: " << metric.min_value << "\n";
        std::cout << "  Max: " << metric.max_value << "\n";
        std::cout << "  Avg: " << metric.average_value << "\n";
        std::cout << "  History: " << metric.history.size() << " samples\n";
    }
}

void RealTimeMonitor::printEnergyMetrics() const {
    std::cout << "\n=== ENERGY METRICS ===\n";
    
    auto energy_con = findMetric("total_energy_consumption");
    auto battery = findMetric("battery_percentage");
    
    if (energy_con) {
        std::cout << "Consumption: " << energy_con->current_value << " W\n";
        std::cout << "Peak: " << energy_con->max_value << " W\n";
        std::cout << "Average: " << energy_con->average_value << " W\n";
    }
    
    if (battery) {
        std::cout << "Battery: " << battery->current_value << "%\n";
        std::cout << "Lowest: " << battery->min_value << "%\n";
    }
}

void RealTimeMonitor::printSecurityMetrics() const {
    std::cout << "\n=== SECURITY METRICS ===\n";
    
    auto security_level = findMetric("security_level");
    if (security_level) {
        std::cout << "Security Level: " << static_cast<int>(security_level->current_value) << "\n";
        std::cout << "  0=Low, 1=Medium, 2=High, 3=Critical\n";
    }
}

void RealTimeMonitor::printOccupancyMetrics() const {
    std::cout << "\n=== OCCUPANCY METRICS ===\n";
    
    auto occupants = findMetric("total_occupants");
    if (occupants) {
        std::cout << "Current Occupants: " << static_cast<int>(occupants->current_value) << "\n";
        std::cout << "Peak: " << static_cast<int>(occupants->max_value) << "\n";
        std::cout << "Average: " << static_cast<int>(occupants->average_value) << "\n";
    }
}

float RealTimeMonitor::getMetricValue(const std::string& metric_name) const {
    const MonitorMetric* metric = findMetric(metric_name);
    return metric ? metric->current_value : 0.0f;
}

const std::deque<float>& RealTimeMonitor::getMetricHistory(const std::string& metric_name) const {
    const MonitorMetric* metric = findMetric(metric_name);
    static std::deque<float> empty;
    return metric ? metric->history : empty;
}

void RealTimeMonitor::printBuildingStatus() const {
    std::cout << "\n=== BUILDING STATUS ===\n";
    
    auto time = findMetric("simulation_time");
    auto occupants = findMetric("total_occupants");
    auto temp = findMetric("average_temperature");
    
    if (time) std::cout << "Simulation Time: " << std::fixed << std::setprecision(2) << time->current_value << "s\n";
    if (occupants) std::cout << "Occupants: " << static_cast<int>(occupants->current_value) << "\n";
    if (temp) std::cout << "Average Temperature: " << temp->current_value << "°C\n";
}

void RealTimeMonitor::printFloorStatus(int floor_number) const {
    std::cout << "\n=== FLOOR " << floor_number << " STATUS ===\n";
    std::cout << "Floor-specific metrics would be displayed here\n";
}

void RealTimeMonitor::printAlerts() const {
    if (active_alerts.empty()) {
        std::cout << "No active alerts\n";
    } else {
        std::cout << "ACTIVE ALERTS:\n";
        for (const auto& alert : active_alerts) {
            std::cout << "  ⚠️  " << alert << "\n";
        }
    }
}

MonitorMetric* RealTimeMonitor::findMetric(const std::string& name) {
    for (auto& metric : metrics) {
        if (metric.name == name) {
            return &metric;
        }
    }
    return nullptr;
}

const MonitorMetric* RealTimeMonitor::findMetric(const std::string& name) const {
    for (const auto& metric : metrics) {
        if (metric.name == name) {
            return &metric;
        }
    }
    return nullptr;
}

void RealTimeMonitor::addMetric(const std::string& name, float value) {
    MonitorMetric* metric = findMetric(name);
    
    if (metric) {
        updateMetric(name, value);
    } else {
        MonitorMetric new_metric;
        new_metric.name = name;
        new_metric.current_value = value;
        new_metric.min_value = value;
        new_metric.max_value = value;
        new_metric.average_value = value;
        new_metric.history.push_back(value);
        metrics.push_back(new_metric);
    }
}

void RealTimeMonitor::updateMetric(const std::string& name, float value) {
    MonitorMetric* metric = findMetric(name);
    if (!metric) return;
    
    metric->current_value = value;
    metric->min_value = std::min(metric->min_value, value);
    metric->max_value = std::max(metric->max_value, value);
    
    metric->history.push_back(value);
    if (metric->history.size() > static_cast<size_t>(history_size)) {
        metric->history.pop_front();
    }
    
    // Recalculate average
    float sum = 0;
    for (float v : metric->history) {
        sum += v;
    }
    metric->average_value = sum / metric->history.size();
}

std::string RealTimeMonitor::getBar(float value, int width) {
    int filled = static_cast<int>(value * width);
    std::string bar = "[";
    
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            if (value > 0.7f) bar += "█";
            else if (value > 0.3f) bar += "▓";
            else bar += "░";
        } else {
            bar += " ";
        }
    }
    bar += "]";
    return bar;
}

std::string RealTimeMonitor::formatValue(float value, const std::string& unit) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value << " " << unit;
    return oss.str();
}

void RealTimeMonitor::checkAlerts(const Building& building) {
    active_alerts.clear();
    
    // Check for critical conditions
    if (building.getEnergySystem().getBatteryPercentage() < 20.0f) {
        active_alerts.push_back("Battery low: " + 
                               std::to_string(static_cast<int>(building.getEnergySystem().getBatteryPercentage())) + "%");
    }
    
    if (building.getSecuritySystem().isIntrusionDetected()) {
        active_alerts.push_back("INTRUSION DETECTED");
    }
    
    if (building.getSecuritySystem().isAlarmActive()) {
        active_alerts.push_back("ALARM ACTIVE");
    }
    
    // Check temperature extremes
    float avg_temp = building.getAverageTemperature();
    if (avg_temp > 28.0f) {
        active_alerts.push_back("High temperature: " + std::to_string(static_cast<int>(avg_temp)) + "°C");
    } else if (avg_temp < 18.0f) {
        active_alerts.push_back("Low temperature: " + std::to_string(static_cast<int>(avg_temp)) + "°C");
    }
}
