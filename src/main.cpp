#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <csignal>
#include <cstdlib>
#include <atomic>
#include "Building.h"
#include "Renderer.h"
#include "HeatMapRenderer.h"
#include "DataExporter.h"
#include "RealTimeMonitor.h"

// Global flag for graceful shutdown
std::atomic<bool> shutdown_requested(false);

// Signal handler for Ctrl+C
void signalHandler(int signal) {
    if (signal == SIGINT) {
        std::cout << "\n\n*** Shutdown requested. Exporting final data and cleaning up... ***\n\n";
        shutdown_requested = true;
    }
}

// Export occupant positions for real-time tracking
void exportOccupantPositions(const Building& building, float timestamp) {
    std::ofstream file("simulation_data/occupants.json");
    
    file << "{\n";
    file << "  \"timestamp\": " << timestamp << ",\n";
    file << "  \"occupants\": [\n";
    
    bool first = true;
    
    // Generate occupant positions based on simulation time
    // This creates deterministic movement patterns
    for (int i = 0; i < building.getTotalOccupants(); i++) {
        const Occupant* occ = building.getOccupant(i);
        if (occ) {
            if (!first) file << ",\n";
            first = false;
            
            // Calculate which floor and room based on time
            int cycle_time = static_cast<int>(timestamp) % 30;
            int floor = (i + cycle_time / 6) % building.getTotalFloors();
            int room = (i * 2 + cycle_time / 2) % 8;
            
            file << "    {\n";
            file << "      \"id\": " << i << ",\n";
            file << "      \"name\": \"" << occ->getName() << "\",\n";
            file << "      \"type\": " << static_cast<int>(occ->getType()) << ",\n";
            file << "      \"floor\": " << floor << ",\n";
            file << "      \"room\": " << room << ",\n";
            file << "      \"position\": {\n";
            file << "        \"x\": " << (room * 12 + 5) << ",\n";
            file << "        \"y\": " << (5 + (i % 3) * 2) << "\n";
            file << "      },\n";
            file << "      \"temperature_preference\": " << occ->getTemperaturePreference() << ",\n";
            file << "      \"status\": \"" << (cycle_time % 15 < 10 ? "in_room" : "moving") << "\"\n";
            file << "    }\n";
        }
    }
    
    file << "  ]\n";
    file << "}\n";
    file.close();
}

int main() {
    std::cout << "=== Building Simulation with Visualization ===\n\n";

    // Register signal handler for graceful shutdown
    std::signal(SIGINT, signalHandler);

    // Create building
    Building office("Sky Tower Office Complex", "123 Tech Street", 
                    BuildingType::COMMERCIAL, 5, Vector3(100, 50, 3.5));

    // Create and add floors
    for (int i = 0; i < 5; i++) {
        Floor floor(i, "Floor " + std::to_string(i), 3.5f);

        // Add rooms to each floor
        int room_types[] = {0, 1, 2, 3, 4};
        for (int j = 0; j < 8; j++) {
            std::string room_name = "Room " + std::to_string(i) + "-" + std::to_string(j);
            Vector3 room_min(j * 10.0f, 0, i * 3.5f);
            Vector3 room_max((j + 1) * 10.0f, 5.0f, (i + 1) * 3.5f);
            AABB room_bounds(room_min, room_max);

            RoomType rtype = static_cast<RoomType>(room_types[j % 5]);
            Room room(j, room_name, rtype, room_bounds, 5);
            room.setHVAC(true);
            if (j % 3 == 0) {
                room.setSecurityCamera(true);
            }

            floor.addRoom(room);
        }

        office.addFloor(floor);
    }

    // Setup energy system
    EnergySource grid(EnergySourceType::GRID, 500.0f, 0.95f);
    EnergySource solar(EnergySourceType::SOLAR, 200.0f, 0.90f);
    EnergySource backup(EnergySourceType::BACKUP_GENERATOR, 300.0f, 0.85f);

    office.getEnergySystem().addEnergySource(grid);
    office.getEnergySystem().addEnergySource(solar);
    office.getEnergySystem().addEnergySource(backup);

    office.getEnergySystem().setSourceOutput(0, 150.0f);
    office.getEnergySystem().setSourceOutput(1, 80.0f);
    office.getEnergySystem().activateSource(0);
    office.getEnergySystem().activateSource(1);

    // Add occupants
    std::cout << "Adding occupants...\n";
    std::vector<int> occupant_ids;

    occupant_ids.push_back(office.addOccupant("Alice Johnson", OccupantType::RESIDENT, 
                                              Vector3(5.0f, 2.5f, 0), 22.0f));
    occupant_ids.push_back(office.addOccupant("Bob Smith", OccupantType::STAFF, 
                                              Vector3(15.0f, 2.5f, 3.5f), 21.5f));
    occupant_ids.push_back(office.addOccupant("Carol Davis", OccupantType::VISITOR, 
                                              Vector3(25.0f, 2.5f, 7.0f), 23.0f));

    // Add occupants to rooms
    Floor* floor0 = office.getFloor(0);
    if (floor0) {
        Room* room0 = floor0->getRoom(0);
        Room* room1 = floor0->getRoom(1);
        if (room0) {
            room0->addOccupant(occupant_ids[0]);
            room0->toggleLights();
        }
        if (room1) {
            room1->addOccupant(occupant_ids[1]);
            room1->toggleLights();
        }
    }

    // Initialize visualization systems
    std::cout << "\n=== Initializing Visualization Systems ===\n";
    
    Renderer renderer(1200, 800);
    renderer.initialize();
    
    HeatMapRenderer heat_renderer(512, 512);
    heat_renderer.setColorMap("thermal");
    
    DataExporter exporter("./simulation_data");
    exporter.startExport();
    
    RealTimeMonitor monitor(100);

    // Run continuous simulation
    std::cout << "\n=== Starting Continuous Simulation ===\n";
    std::cout << "Simulation is running continuously. Press Ctrl+C to stop and export data.\n";
    std::cout << "Data will be exported periodically and at shutdown.\n\n";
    
    office.setSimulationSpeed(10.0f);

    float deltaTime = 0.016f;
    int iteration = 0;
    int export_interval = 1000;  // Export every 1000 iterations (~16 seconds)
    float last_emergency_time = 0.0f;

    while (true) {
        // Update simulation
        office.advanceSimulation(deltaTime);
        
        // Update monitoring
        monitor.update(office);
        
        // Record data
        exporter.recordSnapshot(office, office.getSimulationTime());

        // Print real-time monitor every 50 iterations
        if (iteration % 50 == 0) {
            monitor.printConsoleOverlay(office);
        }

        // Periodic data export
        if (iteration % export_interval == 0 && iteration > 0) {
            static int export_count = 0;
            std::cout << "\n[Auto-Export #" << ++export_count << " at T=" 
                      << office.getSimulationTime() << "s]\n";
            exporter.exportAsCSV("simulation_data.csv");
            exporter.exportAsJSON("simulation_data.json");
            exporter.exportDetailedReport("detailed_report.txt");
            
            // Export occupant positions
            exportOccupantPositions(office, office.getSimulationTime());
            
            // Update heat maps every 30 seconds
            if (iteration % (export_interval * 3) == 0) {
                std::cout << "Updating heat maps...\n";
                heat_renderer.render(office, "temperature_heatmap.ppm");
                heat_renderer.captureOccupancyData(office);
                heat_renderer.render(office, "occupancy_heatmap.ppm");
                heat_renderer.captureEnergyData(office);
                heat_renderer.render(office, "energy_heatmap.ppm");
            }
        }

        // Random emergency trigger (once every 100+ seconds)
        if (office.getSimulationTime() - last_emergency_time > 100.0f && 
            office.getTotalOccupants() > 0) {
            static unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
            static bool emergency_triggered = false;
            
            if (!emergency_triggered && rand() % 1000 < 5) {  // ~0.5% chance per iteration
                std::cout << "\n=== RANDOM EMERGENCY TRIGGERED ===\n";
                office.triggerEmergency("Fire Alarm");
                last_emergency_time = office.getSimulationTime();
                emergency_triggered = true;
                
                exporter.recordSnapshot(office, office.getSimulationTime());
            }
        } else if (office.getTotalOccupants() == 0 && last_emergency_time > 0) {
            // Reset emergency trigger after evacuation
            last_emergency_time = office.getSimulationTime();
        }

        iteration++;
        
        // Check for shutdown request
        if (shutdown_requested) {
            break;
        }
        
        // Sleep briefly to prevent consuming 100% CPU
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    // Final export and cleanup
    std::cout << "\n=== Exporting Final Data ===\n";
    exporter.finishExport();
    exporter.exportAsCSV("simulation_data.csv");
    exporter.exportAsJSON("simulation_data.json");
    exporter.exportDetailedReport("detailed_report.txt");

    // Final heat maps
    std::cout << "Updating final heat maps...\n";
    heat_renderer.render(office, "temperature_heatmap.ppm");
    heat_renderer.captureOccupancyData(office);
    heat_renderer.render(office, "occupancy_heatmap.ppm");
    heat_renderer.captureEnergyData(office);
    heat_renderer.render(office, "energy_heatmap.ppm");

    // Final status
    std::cout << "\n";
    office.printBuildingStatus();

    // Print final reports
    std::cout << "\n=== Final Metrics ===\n";
    monitor.printDetailedMetrics();
    monitor.printEnergyMetrics();
    monitor.printSecurityMetrics();
    monitor.printOccupancyMetrics();

    renderer.shutdown();

    std::cout << "\n=== Continuous Simulation Stopped ===\n";
    std::cout << "Final output files:\n";
    std::cout << "  - simulation_data/simulation_data.csv\n";
    std::cout << "  - simulation_data/simulation_data.json\n";
    std::cout << "  - simulation_data/detailed_report.txt\n";
    std::cout << "  - temperature_heatmap.ppm\n";
    std::cout << "  - occupancy_heatmap.ppm\n";
    std::cout << "  - energy_heatmap.ppm\n";
    std::cout << "Total simulation time: " << office.getSimulationTime() << " seconds\n";

    return 0;
}
