## Building Simulation - Quick Reference Guide

### Core Classes Overview

#### Vector3 & AABB
```cpp
// 3D vector for positions and directions
Vector3 pos(10.0f, 5.0f, 3.5f);
float dist = pos.distance(other_pos);

// Axis-aligned bounding boxes for rooms
AABB bounds(Vector3(0,0,0), Vector3(10,5,3.5));
bool contains = bounds.contains(point);
```

#### Building
The main container managing all systems:
```cpp
Building office("Name", "Address", BuildingType::COMMERCIAL, 5, Vector3(100, 50, 3.5));
office.addOccupant("John", OccupantType::RESIDENT, Vector3(5,2.5,0), 22.0f);
office.advanceSimulation(deltaTime);
office.printBuildingStatus();
```

#### Floors & Rooms
```cpp
Floor floor(0, "Ground Floor", 3.5f);
Room room(0, "Office 1", RoomType::OFFICE, bounds, capacity=10);
room.addOccupant(occupant_id);
room.setTemperature(22.0f);
room.toggleLights();
floor.addRoom(room);
office.addFloor(floor);
```

#### Occupants
```cpp
Occupant occ(id, "Alice", OccupantType::RESIDENT, position, 22.0f);
occ.moveToDestination(new_position);
occ.updatePosition(deltaTime);
double stay_time = occ.getTotalStayTime();
```

### System Features

#### Energy System
- Multiple sources: GRID, SOLAR, WIND, BATTERY, BACKUP_GENERATOR
- Real-time consumption tracking
- Battery management with charging/discharging
- Efficiency calculations
```cpp
EnergySystem& energy = office.getEnergySystem();
energy.addEnergySource(EnergySource(EnergySourceType::SOLAR, 200.0f, 0.90f));
energy.updateConsumption(total_load);
float battery_pct = energy.getBatteryPercentage();
```

#### Security System
- Security levels: LOW, MEDIUM, HIGH, CRITICAL
- Event logging with timestamps
- Zone locking/unlocking
- Alarm management
```cpp
SecuritySystem& security = office.getSecuritySystem();
security.setSecurityLevel(SecurityLevel::HIGH);
security.detectIntrusion("Floor 2", "Motion detected");
security.lockAllZones();
security.activateAlarm();
```

#### HVAC System
- Individual zone temperature control
- Heating/Cooling/Ventilation modes
- Efficiency-based energy consumption
```cpp
HVACSystem& hvac = office.getHVACSystem();
hvac.addZone(zone_id);
hvac.setZoneTargetTemperature(zone_id, 22.0f);
hvac.updateZones(deltaTime);
```

### Environmental Simulation

#### Room Environmental Parameters
- **Temperature**: Affected by HVAC, occupancy, outdoor temp
- **Humidity**: Increases with occupancy, regulated by HVAC
- **CO2 Level**: Increases with occupants, reduced by ventilation
- **Lighting**: 0-100% with energy impact
- **Energy Consumption**: Sum of all systems + per-occupant load

#### Occupancy Patterns
- Track occupant positions and movements
- Movement between rooms at configurable speed
- Temperature preferences per occupant
- Entry/exit time tracking

### Building Operations

#### Simulation Control
```cpp
office.setSimulationSpeed(10.0f);  // 10x speed
office.advanceSimulation(deltaTime);
float time = office.getSimulationTime();
```

#### Emergency Response
```cpp
office.triggerEmergency("Fire Alarm");  // Locks zones, activates alarm
office.initiateEvacuation();            // Full evacuation protocol
```

#### Analytics & Reporting
```cpp
float avg_temp = office.getAverageTemperature();
int avg_occupancy = office.getAverageOccupancy();
float energy_usage = office.getTotalEnergyUsage();
float efficiency = office.getEnergyEfficiency();

office.printBuildingStatus();      // Summary report
office.printDetailedReport();      // Full detailed report
```

### Customization Examples

#### Adding New Room Type
```cpp
// In Room.h, add to RoomType enum:
enum class RoomType { /* ... */, CONFERENCE_ROOM };

// Then use:
Room conf(id, "Conference", RoomType::CONFERENCE_ROOM, bounds, 20);
```

#### Implementing Occupancy Patterns
```cpp
// In Building.cpp, enhance simulateOccupancy():
void Building::simulateOccupancy() {
    for (auto& pair : occupants) {
        Occupant& occ = pair.second;
        // Add intelligent movement AI
        // Schedule-based presence simulation
        // Environmental response (temperature seeking)
    }
}
```

#### Custom Energy Sources
```cpp
// Add wind turbines
EnergySource wind(EnergySourceType::WIND, 500.0f, 0.88f);
office.getEnergySystem().addEnergySource(wind);

// Schedule-based output
if (is_night) {
    office.getEnergySystem().setSourceOutput(solar_idx, 0);
}
```

#### Advanced Room Features
You can extend Room class with:
- Air filtration systems
- Smart blinds/shading
- Fire suppression systems
- Smart thermostats
- Noise level tracking
- Occupancy-based auto-controls

### Performance Optimization

- **O(log n)** room lookup via hash maps
- **O(1)** occupant access
- Minimize object copies - use references
- Batch update environment simulation
- Spatial partitioning for large buildings

### Testing & Validation

The main.cpp includes:
- Building initialization
- 5-floor, 8-room-per-floor layout
- 5 occupants with different types
- Energy system with 3 sources
- Emergency simulation
- Complete evacuation

Modify main.cpp to:
- Test individual systems
- Add performance benchmarks
- Simulate different building types
- Implement longer simulations
- Export data to files

### Building Statistics Tracked

- Total occupants per floor/building
- Average temperature per floor/zone
- Energy consumption (real-time + historical)
- Battery levels and charging rates
- Security events log
- Emergency response times
- Air quality metrics (CO2, humidity)
- Environmental comfort index

### File Organization

- `include/`: All header files with class definitions
- `src/`: Implementation files
- `CMakeLists.txt`: Build configuration
- `bin/`: Compiled executable

### Compilation Notes

- C++17 standard required
- Works on Linux, macOS, Windows (with MSVC/MinGW)
- No external dependencies (pure STL)
- Warnings about signedness comparison - safe to ignore for production
- Default constructors added for unordered_map compatibility

### Next Steps

1. Add 3D visualization (OpenGL/SDL)
2. Implement persistent data storage (JSON/SQLite)
3. Add real-time control UI
4. Integrate ML for occupancy prediction
5. Add water system simulation
6. Implement waste management tracking
7. Create network/connectivity simulation
8. Add calendar-based schedules
