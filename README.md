# Building Simulation System

A comprehensive C++ simulation system for modeling buildings with advanced features including energy management, security, HVAC systems, and occupancy tracking.

## Features

### Core Components
- **Building**: Main container for all building functionality
- **Floors**: Multiple floors with individual temperature and emergency control
- **Rooms**: Detailed room simulation with temperature, humidity, CO2 tracking
- **Occupants**: People simulation with movement, preferences, and time tracking

### Advanced Systems

#### Energy Management
- Multiple energy sources (Grid, Solar, Wind, Battery, Generator)
- Real-time energy consumption tracking
- Battery charging/discharging
- Peak and average consumption analytics
- Efficiency calculations

#### Security System
- Multi-level security (Low, Medium, High, Critical)
- Intrusion detection
- Zone locking/unlocking
- Alarm management
- Comprehensive event logging
- Camera and motion sensor tracking

#### HVAC System
- Multiple climate zones
- Temperature regulation
- Heating/Cooling/Ventilation modes
- Humidity tracking
- Energy consumption per zone
- Dynamic zone activation

#### Environmental Simulation
- Room temperature dynamics
- CO2 level tracking
- Humidity management
- Air quality simulation
- Lighting system with energy impact

### Utilities
- **Vector3**: 3D vector mathematics with dot product, cross product, distance calculations
- **AABB**: Axis-aligned bounding boxes for spatial queries
- **Data Structures**: Hash maps and vectors for efficient storage

## Project Structure

```
building/
├── include/          # Header files
│   ├── Building.h
│   ├── Floor.h
│   ├── Room.h
│   ├── Occupant.h
│   ├── EnergySystem.h
│   ├── SecuritySystem.h
│   ├── HVACSystem.h
│   ├── Vector3.h
│   └── AABB.h
├── src/              # Implementation files
│   ├── main.cpp
│   ├── Building.cpp
│   ├── Floor.cpp
│   ├── Room.cpp
│   ├── Occupant.cpp
│   ├── EnergySystem.cpp
│   ├── SecuritySystem.cpp
│   └── HVACSystem.cpp
├── CMakeLists.txt    # Build configuration
└── build/            # Build output directory
```

## Building the Project

### Prerequisites
- C++17 compatible compiler (g++, clang, MSVC)
- CMake 3.10 or higher

### Using CMake
```bash
cd building
mkdir -p build
cd build
cmake ..
make
```

### Running the Simulation
```bash
./bin/building_simulation
```

## Usage Example

```cpp
// Create a building
Building office("Sky Tower", "123 Tech Street", BuildingType::COMMERCIAL, 5, Vector3(100, 50, 3.5));

// Add floors
for (int i = 0; i < 5; i++) {
    Floor floor(i, "Floor " + std::to_string(i));
    // Add rooms to floor
    office.addFloor(floor);
}

// Add occupants
int occupant_id = office.addOccupant("John Doe", OccupantType::RESIDENT, Vector3(10, 5, 0), 22.0f);

// Add energy sources
EnergySource solar(EnergySourceType::SOLAR, 200.0f, 0.90f);
office.getEnergySystem().addEnergySource(solar);

// Run simulation
office.setSimulationSpeed(10.0f);
office.advanceSimulation(0.016f);

// Get status
office.printBuildingStatus();
```

## Data Structures

### Room
- Temperature, humidity, CO2 levels
- Lighting system with energy tracking
- Occupancy management
- Security camera support
- Door locking mechanism
- HVAC zone assignment

### Occupant
- Position tracking in 3D space
- Movement simulation
- Temperature preferences
- Entry/exit time tracking
- Occupant type classification

### EnergySystem
- Multiple energy sources with individual outputs
- Battery storage system
- Real-time consumption tracking
- Historical data for analytics
- Peak demand management

### SecuritySystem
- Event logging with timestamps
- Multi-level security protocols
- Zone-based access control
- Alarm management
- Intrusion detection

### HVACSystem
- Per-zone temperature control
- Outdoor condition simulation
- Energy consumption per zone
- Heating, cooling, and ventilation modes

## Simulation Features

- **Real-time clock**: Tracks simulation time with configurable speed multiplier
- **Environmental dynamics**: Temperature changes, air quality degradation
- **Occupancy patterns**: Movement and interaction simulation
- **Energy flows**: Generation and consumption balancing
- **Emergency response**: Multi-floor evacuation procedures
- **Analytics**: Energy efficiency, peak loads, occupancy metrics

## Customization

You can easily extend the system by:
- Adding new room types
- Creating custom building types
- Implementing new energy sources
- Adding additional sensors and controls
- Creating specialized occupant behaviors

## Performance Characteristics

- Efficient O(log n) room lookup via hash maps
- Direct array access for simulation updates
- Minimal memory footprint per occupant
- Scalable to large building complexes

## Future Enhancements

- 3D visualization with OpenGL
- Advanced pathfinding for occupants
- Water system simulation
- Waste management tracking
- Network/connectivity simulation
- Machine learning-based optimization
- Real-time data export

## License

This is a demonstration project for educational purposes.

## Author

Building Simulation System v1.0
