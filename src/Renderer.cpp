#include "Renderer.h"
#include <cmath>
#include <iostream>
#include <sstream>

Renderer::Renderer(int width, int height)
    : width(width), height(height), running(true),
      camera_distance(100.0f), camera_angle_x(0.3f), camera_angle_y(0.5f),
      sdl_window(nullptr), sdl_renderer(nullptr), sdl_context(nullptr) {}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize() {
    // Note: SDL2 initialization would go here
    // This is a simplified version without full SDL dependency for compatibility
    std::cout << "Renderer initialized (" << width << "x" << height << ")\n";
    std::cout << "Camera distance: " << camera_distance << "\n";
    return true;
}

void Renderer::shutdown() {
    std::cout << "Renderer shutdown\n";
}

void Renderer::startFrame() {
    vertices.clear();
}

void Renderer::renderBuilding(const Building& building) {
    std::cout << "Rendering building: " << building.getName() << "\n";
    
    // Render each floor
    for (int i = 0; i < building.getTotalFloors(); i++) {
        const Floor* floor = building.getFloor(i);
        if (floor) {
            renderFloor(*floor, i);
        }
    }
    
    // Render occupants
    renderOccupants(building);
}

void Renderer::renderFloor(const Floor& floor, int floor_number) {
    float z_position = floor_number * 3.5f;
    
    // Draw floor base
    drawCube(50, 0.2f, z_position, 100, 0.4f, 100,
             100, 100, 100); // Gray floor
    
    // Render rooms on this floor
    auto room_ids = floor.getAllRoomIds();
    for (int room_id : room_ids) {
        const Room* room = floor.getRoom(room_id);
        if (room) {
            renderRoom(*room);
        }
    }
}

void Renderer::renderRoom(const Room& room) {
    const AABB& bounds = room.getBounds();
    Vector3 center = bounds.getCenter();
    Vector3 size = bounds.getSize();
    
    // Color based on temperature (blue=cold, red=hot)
    float temp = room.getTemperature();
    float normalized_temp = (temp - 15.0f) / (30.0f - 15.0f); // 15-30°C range
    normalized_temp = std::max(0.0f, std::min(1.0f, normalized_temp));
    
    unsigned char r = static_cast<unsigned char>(normalized_temp * 255);
    unsigned char b = static_cast<unsigned char>((1.0f - normalized_temp) * 255);
    unsigned char g = 100;
    
    drawCube(center.x, center.y, center.z, size.x, size.y, size.z, r, g, b);
    
    // Draw room info as text (simplified)
    std::string room_label = room.getName() + " (" + std::to_string(room.getOccupantCount()) + ")";
    drawText(center.x, center.y, room_label, 255, 255, 255);
}

void Renderer::renderOccupants(const Building& building) {
    // Render each occupant as a sphere
    for (int i = 0; i < building.getTotalOccupants(); i++) {
        const Occupant* occ = building.getOccupant(i);
        if (occ) {
            const Vector3& pos = occ->getPosition();
            // Color by occupant type
            unsigned char r = 255, g = 200, b = 100; // Default orange
            
            switch (occ->getType()) {
                case OccupantType::STAFF:
                    r = 100; g = 150; b = 255; break; // Blue
                case OccupantType::SECURITY:
                    r = 255; g = 100; b = 100; break; // Red
                case OccupantType::MAINTENANCE:
                    r = 100; g = 255; b = 100; break; // Green
                case OccupantType::VISITOR:
                    r = 255; g = 255; b = 100; break; // Yellow
                default:
                    break;
            }
            
            drawSphere(pos.x, pos.y, pos.z, 0.5f, r, g, b);
        }
    }
}

void Renderer::renderEnergyFlow(const Building& building) {
    const EnergySystem& energy = building.getEnergySystem();
    
    std::cout << "\n=== Energy Flow Visualization ===\n";
    std::cout << "Generation: " << energy.getTotalGenerated() << " kW\n";
    std::cout << "Consumption: " << energy.getTotalConsumption() << " kW\n";
    std::cout << "Battery: " << energy.getBatteryPercentage() << "%\n";
    
    // Draw energy flow arrows
    if (energy.getTotalGenerated() > 0) {
        // Green arrow for generation
        drawLine(10, 5, 50, 30, 5, 50, 0, 255, 0);
    }
    if (energy.getTotalConsumption() > 0) {
        // Red arrow for consumption
        drawLine(30, 5, 50, 50, 5, 50, 255, 0, 0);
    }
}

void Renderer::renderSecurityStatus(const Building& building) {
    const SecuritySystem& security = building.getSecuritySystem();
    
    std::cout << "\n=== Security Status ===\n";
    std::cout << "Alarm Active: " << (security.isAlarmActive() ? "YES" : "NO") << "\n";
    std::cout << "Intrusion: " << (security.isIntrusionDetected() ? "DETECTED" : "Clear") << "\n";
    std::cout << "Events Logged: " << security.getEventLogSize() << "\n";
}

void Renderer::renderUI(const Building& building) {
    std::cout << "\n=== Building Status HUD ===\n";
    std::cout << "Time: " << building.getSimulationTime() << "s\n";
    std::cout << "Occupants: " << building.getTotalOccupants() << "\n";
    std::cout << "Avg Temp: " << building.getAverageTemperature() << "°C\n";
    std::cout << "Energy Usage: " << building.getTotalEnergyUsage() << "W\n";
}

void Renderer::endFrame() {
    // Frame complete - would present to screen in real SDL implementation
}

void Renderer::drawCube(float x, float y, float z, float width, float height, float depth,
                        unsigned char r, unsigned char g, unsigned char b) {
    // Store cube vertices for rendering
    Point3D p(x, y, z, r, g, b);
    vertices.push_back(p);
}

void Renderer::drawSphere(float x, float y, float z, float radius,
                          unsigned char r, unsigned char g, unsigned char b) {
    Point3D p(x, y, z, r, g, b);
    vertices.push_back(p);
}

void Renderer::drawLine(float x1, float y1, float z1, float x2, float y2, float z2,
                        unsigned char r, unsigned char g, unsigned char b) {
    vertices.push_back(Point3D(x1, y1, z1, r, g, b));
    vertices.push_back(Point3D(x2, y2, z2, r, g, b));
}

void Renderer::drawText(float x, float y, const std::string& text,
                        unsigned char r, unsigned char g, unsigned char b) {
    // Text would be rendered at screen position (x, y)
    // In a full implementation, this would use SDL text rendering
}

void Renderer::rotateCamera(float dx, float dy) {
    camera_angle_x += dy * 0.01f;
    camera_angle_y += dx * 0.01f;
}

void Renderer::zoomCamera(float delta) {
    camera_distance += delta * 5.0f;
    camera_distance = std::max(10.0f, std::min(500.0f, camera_distance));
}

void Renderer::resetCamera() {
    camera_distance = 100.0f;
    camera_angle_x = 0.3f;
    camera_angle_y = 0.5f;
}

Point3D Renderer::projectPoint(const Point3D& p) {
    // Simple orthographic projection
    return Point3D(p.x, p.y, p.z, p.r, p.g, p.b);
}

void Renderer::drawPixel(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    // Draw a single pixel at (x, y)
}
