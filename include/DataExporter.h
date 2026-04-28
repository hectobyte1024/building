#ifndef DATA_EXPORTER_H
#define DATA_EXPORTER_H

#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sys/stat.h>
#include "Building.h"

struct BuildingSnapshot {
    float timestamp;
    int total_occupants;
    float average_temperature;
    float total_energy_consumption;
    float battery_percentage;
    float security_level;
    int emergency_events;
};

class DataExporter {
public:
    DataExporter(const std::string& output_dir = "./visualization_data");
    
    // Export functions
    void startExport();
    void recordSnapshot(const Building& building, float time);
    void finishExport();

    // Export formats
    void exportAsCSV(const std::string& filename);
    void exportAsJSON(const std::string& filename);
    void exportDetailedReport(const std::string& filename);

    // Real-time logging
    void logEvent(const std::string& event_type, const std::string& description);
    void logEnergyData(const Building& building, float timestamp);
    void logSecurityEvent(const Building& building, float timestamp);

    // Getters
    const std::vector<BuildingSnapshot>& getSnapshots() const { return snapshots; }
    const std::string& getOutputDirectory() const { return output_dir; }

private:
    std::string output_dir;
    std::vector<BuildingSnapshot> snapshots;
    std::vector<std::string> event_log;
    
    void createOutputDirectory();
    std::string getCurrentTimestamp();
    std::string floatToString(float value, int precision = 2);
};

#endif // DATA_EXPORTER_H
