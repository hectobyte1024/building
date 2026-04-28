#ifndef HEAT_MAP_RENDERER_H
#define HEAT_MAP_RENDERER_H

#include <vector>
#include <string>
#include <array>
#include "Building.h"

struct HeatMapPixel {
    float value;      // 0-1 normalized value
    float temperature;
    int room_id;
};

class HeatMapRenderer {
public:
    HeatMapRenderer(int width = 1024, int height = 768);
    ~HeatMapRenderer();

    // Initialize and render
    void render(const Building& building, const std::string& filename);
    void renderFloorHeatMap(const Floor& floor, int floor_number, 
                           const std::string& filename);

    // Data collection
    void captureTemperatureData(const Building& building);
    void captureOccupancyData(const Building& building);
    void captureEnergyData(const Building& building);
    void captureAirQualityData(const Building& building);

    // Utilities
    void setColorMap(const std::string& map_type); // "thermal", "viridis", "jet"
    std::string getOutputPath() const { return output_path; }

private:
    int width, height;
    std::string output_path;
    std::string color_map_type;
    std::vector<HeatMapPixel> heat_data;

    // Helper functions
    void normalizeData();
    void getColorForValue(float value, unsigned char& r, unsigned char& g, unsigned char& b);
    void saveImagePPM(const std::string& filename, 
                      const std::vector<std::array<unsigned char, 3>>& pixels);
};

#endif // HEAT_MAP_RENDERER_H
