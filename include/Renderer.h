#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include <memory>
#include <string>
#include "Building.h"

// Simple 3D point structure for rendering
struct Point3D {
    float x, y, z;
    unsigned char r, g, b;

    Point3D(float x = 0, float y = 0, float z = 0, 
            unsigned char r = 255, unsigned char g = 255, unsigned char b = 255)
        : x(x), y(y), z(z), r(r), g(g), b(b) {}
};

class Renderer {
public:
    Renderer(int width = 1200, int height = 800);
    ~Renderer();

    // Initialization
    bool initialize();
    void shutdown();

    // Rendering
    void startFrame();
    void renderBuilding(const Building& building);
    void renderFloor(const Floor& floor, int floor_number);
    void renderRoom(const Room& room);
    void renderOccupants(const Building& building);
    void renderEnergyFlow(const Building& building);
    void renderSecurityStatus(const Building& building);
    void renderUI(const Building& building);
    void endFrame();

    // Utilities
    void drawCube(float x, float y, float z, float width, float height, float depth,
                  unsigned char r, unsigned char g, unsigned char b);
    void drawSphere(float x, float y, float z, float radius,
                    unsigned char r, unsigned char g, unsigned char b);
    void drawLine(float x1, float y1, float z1, float x2, float y2, float z2,
                  unsigned char r, unsigned char g, unsigned char b);
    void drawText(float x, float y, const std::string& text,
                  unsigned char r = 255, unsigned char g = 255, unsigned char b = 255);

    // Camera control
    void rotateCamera(float dx, float dy);
    void zoomCamera(float delta);
    void resetCamera();

    // Getters
    bool isRunning() const { return running; }
    void setRunning(bool r) { running = r; }

private:
    int width, height;
    bool running;
    
    // Camera
    float camera_distance;
    float camera_angle_x;
    float camera_angle_y;
    
    // State
    std::vector<Point3D> vertices;
    void* sdl_window;    // SDL_Window*
    void* sdl_renderer;  // SDL_Renderer*
    void* sdl_context;   // SDL context

    // Helper functions
    Point3D projectPoint(const Point3D& p);
    void drawPixel(int x, int y, unsigned char r, unsigned char g, unsigned char b);
};

#endif // RENDERER_H
