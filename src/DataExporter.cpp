#include "DataExporter.h"
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <ctime>
#include <iomanip>
#include <array>

DataExporter::DataExporter(const std::string& output_dir)
    : output_dir(output_dir) {
    createOutputDirectory();
}

void DataExporter::startExport() {
    snapshots.clear();
    event_log.clear();
    std::cout << "Data export started. Output directory: " << output_dir << "\n";
}

void DataExporter::recordSnapshot(const Building& building, float time) {
    BuildingSnapshot snapshot;
    snapshot.timestamp = time;
    snapshot.total_occupants = building.getTotalOccupants();
    snapshot.average_temperature = building.getAverageTemperature();
    snapshot.total_energy_consumption = building.getTotalEnergyUsage();
    snapshot.battery_percentage = building.getEnergySystem().getBatteryPercentage();
    snapshot.security_level = static_cast<float>(building.getSecuritySystem().getSecurityLevel());
    snapshot.emergency_events = building.getSecuritySystem().getEventLogSize();
    
    snapshots.push_back(snapshot);
}

void DataExporter::finishExport() {
    std::cout << "Data export finished. Recorded " << snapshots.size() << " snapshots\n";
}

void DataExporter::exportAsCSV(const std::string& filename) {
    std::ofstream file(output_dir + "/" + filename);
    
    // Header
    file << "Timestamp,Occupants,AvgTemperature,EnergyConsumption,BatteryPercentage,SecurityLevel,EmergencyEvents\n";
    
    // Data rows
    for (const auto& snapshot : snapshots) {
        file << snapshot.timestamp << ","
             << snapshot.total_occupants << ","
             << snapshot.average_temperature << ","
             << snapshot.total_energy_consumption << ","
             << snapshot.battery_percentage << ","
             << snapshot.security_level << ","
             << snapshot.emergency_events << "\n";
    }
    
    file.close();
    std::cout << "Exported CSV: " << filename << " (" << snapshots.size() << " records)\n";
}

void DataExporter::exportAsJSON(const std::string& filename) {
    std::ofstream file(output_dir + "/" + filename);
    
    file << "{\n";
    file << "  \"metadata\": {\n";
    file << "    \"timestamp\": \"" << getCurrentTimestamp() << "\",\n";
    file << "    \"total_snapshots\": " << snapshots.size() << ",\n";
    file << "    \"duration_seconds\": " << (snapshots.empty() ? 0 : snapshots.back().timestamp) << "\n";
    file << "  },\n";
    file << "  \"snapshots\": [\n";
    
    for (size_t i = 0; i < snapshots.size(); i++) {
        const auto& snapshot = snapshots[i];
        file << "    {\n";
        file << "      \"timestamp\": " << snapshot.timestamp << ",\n";
        file << "      \"occupants\": " << snapshot.total_occupants << ",\n";
        file << "      \"avg_temperature\": " << floatToString(snapshot.average_temperature) << ",\n";
        file << "      \"energy_consumption_w\": " << floatToString(snapshot.total_energy_consumption) << ",\n";
        file << "      \"battery_percentage\": " << floatToString(snapshot.battery_percentage) << ",\n";
        file << "      \"security_level\": " << static_cast<int>(snapshot.security_level) << ",\n";
        file << "      \"emergency_events\": " << snapshot.emergency_events << "\n";
        file << "    }" << (i < snapshots.size() - 1 ? "," : "") << "\n";
    }
    
    file << "  ],\n";
    file << "  \"events\": [\n";
    
    for (size_t i = 0; i < event_log.size(); i++) {
        file << "    \"" << event_log[i] << "\"" << (i < event_log.size() - 1 ? "," : "") << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
    
    file.close();
    std::cout << "Exported JSON: " << filename << "\n";
}

void DataExporter::exportDetailedReport(const std::string& filename) {
    std::ofstream file(output_dir + "/" + filename);
    
    file << "=== BUILDING SIMULATION DETAILED REPORT ===\n";
    file << "Generated: " << getCurrentTimestamp() << "\n\n";
    
    file << "SUMMARY STATISTICS\n";
    file << "------------------\n";
    
    if (!snapshots.empty()) {
        float avg_occupants = 0, avg_temp = 0, avg_energy = 0, avg_battery = 0;
        
        for (const auto& s : snapshots) {
            avg_occupants += s.total_occupants;
            avg_temp += s.average_temperature;
            avg_energy += s.total_energy_consumption;
            avg_battery += s.battery_percentage;
        }
        
        avg_occupants /= snapshots.size();
        avg_temp /= snapshots.size();
        avg_energy /= snapshots.size();
        avg_battery /= snapshots.size();
        
        file << "Average Occupants: " << floatToString(avg_occupants) << "\n";
        file << "Average Temperature: " << floatToString(avg_temp) << "°C\n";
        file << "Average Energy Consumption: " << floatToString(avg_energy) << "W\n";
        file << "Average Battery Level: " << floatToString(avg_battery) << "%\n";
        file << "Duration: " << floatToString(snapshots.back().timestamp) << "s\n\n";
    }
    
    file << "EVENT LOG\n";
    file << "---------\n";
    for (const auto& event : event_log) {
        file << event << "\n";
    }
    
    file.close();
    std::cout << "Exported detailed report: " << filename << "\n";
}

void DataExporter::logEvent(const std::string& event_type, const std::string& description) {
    std::string entry = "[" + getCurrentTimestamp() + "] " + event_type + ": " + description;
    event_log.push_back(entry);
}

void DataExporter::logEnergyData(const Building& building, float timestamp) {
    const EnergySystem& energy = building.getEnergySystem();
    std::string log = "[ENERGY] Time:" + floatToString(timestamp) +
                      " Gen:" + floatToString(energy.getTotalGenerated()) +
                      " Con:" + floatToString(energy.getTotalConsumption()) +
                      " Batt:" + floatToString(energy.getBatteryPercentage()) + "%";
    logEvent("ENERGY", log);
}

void DataExporter::logSecurityEvent(const Building& building, float timestamp) {
    const SecuritySystem& security = building.getSecuritySystem();
    if (security.isIntrusionDetected()) {
        logEvent("SECURITY", "Intrusion detected at T=" + floatToString(timestamp));
    }
    if (security.isAlarmActive()) {
        logEvent("ALARM", "Active at T=" + floatToString(timestamp));
    }
}

void DataExporter::createOutputDirectory() {
#ifdef _WIN32
    mkdir(output_dir.c_str());
#else
    struct stat st;
    if (stat(output_dir.c_str(), &st) == -1) {
        mkdir(output_dir.c_str(), 0755);
    }
#endif
}

std::string DataExporter::getCurrentTimestamp() {
    auto now = std::time(nullptr);
    auto tm = std::localtime(&now);
    
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string DataExporter::floatToString(float value, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}
