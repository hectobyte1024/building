#include "HeatMapRenderer.h"
#include <fstream>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <array>

HeatMapRenderer::HeatMapRenderer(int width, int height)
    : width(width), height(height), output_path("./heatmaps"),
      color_map_type("thermal") {}

HeatMapRenderer::~HeatMapRenderer() {}

void HeatMapRenderer::render(const Building& building, const std::string& filename) {
    std::cout << "Rendering building heat map...\n";
    
    // Capture temperature data from all floors
    captureTemperatureData(building);
    
    // Normalize data to 0-1 range
    normalizeData();
    
    // Generate pixel data
    std::vector<std::array<unsigned char, 3>> pixels(width * height);
    
    for (int i = 0; i < static_cast<int>(heat_data.size()) && i < width * height; i++) {
        unsigned char r, g, b;
        getColorForValue(heat_data[i].value, r, g, b);
        pixels[i] = {r, g, b};
    }
    
    // Fill remaining pixels with black
    for (int i = heat_data.size(); i < width * height; i++) {
        pixels[i] = {0, 0, 0};
    }
    
    // Save as PPM image
    saveImagePPM(filename, pixels);
    std::cout << "Heat map saved to: " << filename << "\n";
}

void HeatMapRenderer::renderFloorHeatMap(const Floor& floor, int floor_number,
                                         const std::string& filename) {
    std::cout << "Rendering floor " << floor_number << " heat map...\n";
    
    // Generate pixel data
    std::vector<std::array<unsigned char, 3>> pixels(width * height);
    
    auto room_ids = floor.getAllRoomIds();
    for (size_t i = 0; i < room_ids.size() && i < width * height; i++) {
        const Room* room = floor.getRoom(room_ids[i]);
        if (room) {
            float normalized_temp = (room->getTemperature() - 15.0f) / 15.0f;
            normalized_temp = std::max(0.0f, std::min(1.0f, normalized_temp));
            
            unsigned char r, g, b;
            getColorForValue(normalized_temp, r, g, b);
            pixels[i] = {r, g, b};
        }
    }
    
    saveImagePPM(filename, pixels);
}

void HeatMapRenderer::captureTemperatureData(const Building& building) {
    heat_data.clear();
    
    // Collect temperature from all rooms
    for (int f = 0; f < building.getTotalFloors(); f++) {
        const Floor* floor = building.getFloor(f);
        if (floor) {
            auto room_ids = floor->getAllRoomIds();
            for (int room_id : room_ids) {
                const Room* room = floor->getRoom(room_id);
                if (room) {
                    HeatMapPixel pixel;
                    pixel.temperature = room->getTemperature();
                    pixel.value = pixel.temperature;
                    pixel.room_id = room_id;
                    heat_data.push_back(pixel);
                }
            }
        }
    }
}

void HeatMapRenderer::captureOccupancyData(const Building& building) {
    heat_data.clear();
    
    // Create occupancy heat map
    for (int f = 0; f < building.getTotalFloors(); f++) {
        const Floor* floor = building.getFloor(f);
        if (floor) {
            auto room_ids = floor->getAllRoomIds();
            for (int room_id : room_ids) {
                const Room* room = floor->getRoom(room_id);
                if (room) {
                    HeatMapPixel pixel;
                    float occupancy_ratio = static_cast<float>(room->getOccupantCount()) / room->getCapacity();
                    pixel.value = occupancy_ratio;
                    pixel.room_id = room_id;
                    heat_data.push_back(pixel);
                }
            }
        }
    }
}

void HeatMapRenderer::captureEnergyData(const Building& building) {
    heat_data.clear();
    
    // Create energy consumption heat map
    for (int f = 0; f < building.getTotalFloors(); f++) {
        const Floor* floor = building.getFloor(f);
        if (floor) {
            auto room_ids = floor->getAllRoomIds();
            for (int room_id : room_ids) {
                const Room* room = floor->getRoom(room_id);
                if (room) {
                    HeatMapPixel pixel;
                    // Normalize energy to 0-1 (assuming max 500W per room)
                    pixel.value = room->getEnergyConsumption() / 500.0f;
                    pixel.room_id = room_id;
                    heat_data.push_back(pixel);
                }
            }
        }
    }
}

void HeatMapRenderer::captureAirQualityData(const Building& building) {
    heat_data.clear();
    
    // Create air quality (CO2) heat map
    for (int f = 0; f < building.getTotalFloors(); f++) {
        const Floor* floor = building.getFloor(f);
        if (floor) {
            auto room_ids = floor->getAllRoomIds();
            for (int room_id : room_ids) {
                const Room* room = floor->getRoom(room_id);
                if (room) {
                    HeatMapPixel pixel;
                    // CO2: 400-1000 ppm range
                    pixel.value = (room->getCO2Level() - 400.0f) / 600.0f;
                    pixel.value = std::max(0.0f, std::min(1.0f, pixel.value));
                    pixel.room_id = room_id;
                    heat_data.push_back(pixel);
                }
            }
        }
    }
}

void HeatMapRenderer::setColorMap(const std::string& map_type) {
    color_map_type = map_type;
    std::cout << "Color map set to: " << map_type << "\n";
}

void HeatMapRenderer::normalizeData() {
    if (heat_data.empty()) return;
    
    // Find min and max
    float min_val = heat_data[0].value;
    float max_val = heat_data[0].value;
    
    for (const auto& pixel : heat_data) {
        min_val = std::min(min_val, pixel.value);
        max_val = std::max(max_val, pixel.value);
    }
    
    // Normalize to 0-1
    float range = max_val - min_val;
    if (range > 0) {
        for (auto& pixel : heat_data) {
            pixel.value = (pixel.value - min_val) / range;
        }
    }
}

void HeatMapRenderer::getColorForValue(float value, unsigned char& r, unsigned char& g, unsigned char& b) {
    // Clamp value to 0-1
    value = std::max(0.0f, std::min(1.0f, value));
    
    if (color_map_type == "thermal") {
        // Blue -> Green -> Red
        if (value < 0.5f) {
            b = 255;
            g = static_cast<unsigned char>(value * 2.0f * 255);
            r = 0;
        } else {
            r = static_cast<unsigned char>((value - 0.5f) * 2.0f * 255);
            g = static_cast<unsigned char>((1.0f - value) * 2.0f * 255);
            b = 0;
        }
    } else if (color_map_type == "viridis") {
        // Purple -> Blue -> Green -> Yellow
        if (value < 0.33f) {
            r = static_cast<unsigned char>(value / 0.33f * 100);
            g = 0;
            b = static_cast<unsigned char>(255 - value / 0.33f * 100);
        } else if (value < 0.66f) {
            r = 0;
            g = static_cast<unsigned char>((value - 0.33f) / 0.33f * 255);
            b = static_cast<unsigned char>(255 - (value - 0.33f) / 0.33f * 255);
        } else {
            r = static_cast<unsigned char>((value - 0.66f) / 0.34f * 255);
            g = 255;
            b = 0;
        }
    } else { // jet colormap
        if (value < 0.25f) {
            r = 0;
            g = 0;
            b = static_cast<unsigned char>(255 * value / 0.25f);
        } else if (value < 0.5f) {
            r = 0;
            g = static_cast<unsigned char>(255 * (value - 0.25f) / 0.25f);
            b = 255;
        } else if (value < 0.75f) {
            r = static_cast<unsigned char>(255 * (value - 0.5f) / 0.25f);
            g = 255;
            b = 0;
        } else {
            r = 255;
            g = static_cast<unsigned char>(255 * (1.0f - (value - 0.75f) / 0.25f));
            b = 0;
        }
    }
}

void HeatMapRenderer::saveImagePPM(const std::string& filename,
                                   const std::vector<std::array<unsigned char, 3>>& pixels) {
    std::ofstream file(filename, std::ios::binary);
    
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << "\n";
        return;
    }
    
    // PPM header
    file << "P6\n";
    file << width << " " << height << "\n";
    file << "255\n";
    
    // Pixel data
    for (int i = 0; i < height * width && i < static_cast<int>(pixels.size()); i++) {
        file.write(reinterpret_cast<const char*>(pixels[i].data()), 3);
    }
    
    file.close();
}
