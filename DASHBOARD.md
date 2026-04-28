# Building Simulation Web Dashboard

A modern, real-time web dashboard for monitoring the building simulation with live metrics, charts, and heatmaps.

## Features

✨ **Real-Time Monitoring**
- Live building status (temperature, occupancy, energy, battery)
- Animated status cards with color-coded alerts
- Auto-refreshing every second

📊 **Interactive Charts**
- Temperature history
- Occupancy over time
- Energy consumption trends
- Battery level tracking

🔥 **Heat Maps**
- Temperature distribution across rooms
- Occupancy patterns
- Energy consumption visualization

📈 **Summary Statistics**
- Occupancy stats (current, average, peak)
- Temperature analysis (min, max, average)
- Energy metrics and battery levels
- Event logging

🎨 **Modern UI**
- Responsive Bootstrap design
- Dark theme optimized for 24/7 monitoring
- Smooth animations and transitions
- Mobile-friendly layout

## Installation

### 1. Install Python Dependencies

```bash
cd ~/Documents/building
pip install -r requirements.txt
```

Or use a virtual environment (recommended):

```bash
cd ~/Documents/building
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

## Running the Dashboard

### Terminal 1: Start the Simulation

```bash
cd ~/Documents/building
./build/bin/building_simulation
```

The simulation will run continuously and update the data files. Press Ctrl+C to stop.

### Terminal 2: Start the Web Dashboard

```bash
cd ~/Documents/building
python3 web_dashboard.py
```

Or if using a virtual environment:

```bash
source venv/bin/activate
python3 web_dashboard.py
```

You'll see output like:
```
Building Simulation Web Dashboard
==================================================
Data directory: /home/hectobyte1024/Documents/building/simulation_data
Server starting at: http://localhost:5000
Dashboard: http://localhost:5000
API: http://localhost:5000/api/status
==================================================
```

### Step 3: Open in Browser

Navigate to: **http://localhost:5000**

## API Endpoints

The dashboard exposes RESTful APIs for integration with other tools:

- **`GET /api/status`** - Current building status (occupants, temperature, energy, etc.)
- **`GET /api/history`** - Historical metrics data for charting
- **`GET /api/stats`** - Summary statistics
- **`GET /api/events`** - Event log
- **`GET /api/heatmap/temperature`** - Temperature heatmap image (PPM)
- **`GET /api/heatmap/occupancy`** - Occupancy heatmap image (PPM)
- **`GET /api/heatmap/energy`** - Energy heatmap image (PPM)

### Example API Calls

```bash
# Get current status
curl http://localhost:5000/api/status | jq

# Get last 500 data points
curl http://localhost:5000/api/history | jq

# Get summary stats
curl http://localhost:5000/api/stats | jq

# Download temperature heatmap
curl http://localhost:5000/api/heatmap/temperature > temp_map.ppm
```

## Dashboard Screenshots

### Status Overview
- Real-time metrics for occupancy, temperature, energy, and battery
- Security level indicator with alert colors

### Charts Section
- 4 interactive charts showing metrics over time
- Last 100 data points for performance
- Smooth animations and responsive design

### Heatmaps
- Temperature distribution visualization
- Occupancy patterns
- Energy consumption by room

### Statistics
- Aggregate metrics and trends
- Min/max/average calculations
- Event log with timestamps

## Troubleshooting

### "No data available" message
- Make sure the simulation is running in another terminal
- Wait a few seconds for the first data to be written
- Check that `simulation_data/simulation_data.json` exists

### Port 5000 already in use
Change the port in `web_dashboard.py`:
```python
app.run(debug=True, host='0.0.0.0', port=8000, use_reloader=False)
```
Then access at `http://localhost:8000`

### Charts not updating
- Check browser console for errors (F12 → Console)
- Ensure the simulation is actively writing data
- Reload the page

### Heatmaps not displaying
- Verify `.ppm` files exist in the working directory
- The simulation must generate heatmaps (they update every 30 seconds)

## Architecture

```
Web Dashboard
    ├── Frontend (HTML/CSS/JavaScript)
    │   ├── Status cards
    │   ├── Chart.js graphs
    │   └── Bootstrap layout
    │
    ├── Flask Backend (Python)
    │   ├── /api/status
    │   ├── /api/history
    │   ├── /api/stats
    │   ├── /api/events
    │   └── /api/heatmap/*
    │
    └── Data Sources
        ├── simulation_data.json
        ├── simulation_data.csv
        ├── temperature_heatmap.ppm
        ├── occupancy_heatmap.ppm
        └── energy_heatmap.ppm
```

## Technologies Used

- **Frontend**: HTML5, CSS3, JavaScript (ES6+)
- **Charts**: Chart.js 3.7
- **UI Framework**: Bootstrap 5
- **Backend**: Python Flask
- **Data Format**: JSON, CSV, PPM (image)

## Performance Notes

- Dashboard updates metrics every 1 second
- Heatmaps refresh every 10 seconds (cached)
- Charts limited to 100 recent data points for performance
- Event log shows last 50 events
- Browser auto-caches static assets (CSS, JS)

## Future Enhancements

- [ ] WebSocket support for truly real-time updates
- [ ] 3D building visualization with Three.js
- [ ] Customizable alert thresholds
- [ ] Data export/download
- [ ] Multi-floor visualization
- [ ] Zoom/pan on charts
- [ ] Time-range filtering
- [ ] Dark/light theme toggle

## License

Part of the Building Simulation project.
