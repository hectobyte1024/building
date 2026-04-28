#!/usr/bin/env python3
"""
Web Dashboard for Building Simulation
Provides real-time visualization of building metrics via Flask + WebSocket
"""

from flask import Flask, render_template, jsonify, request, send_file
from flask_cors import CORS
import json
import os
import csv
from datetime import datetime
from pathlib import Path
import threading
import time

app = Flask(__name__, template_folder='.', static_folder='.')
CORS(app)

# Configuration
SIMULATION_DATA_DIR = './simulation_data'
DATA_FILE = os.path.join(SIMULATION_DATA_DIR, 'simulation_data.json')
CSV_FILE = os.path.join(SIMULATION_DATA_DIR, 'simulation_data.csv')

class SimulationDataCache:
    """Thread-safe cache for simulation data"""
    def __init__(self):
        self.data = None
        self.csv_data = None
        self.last_update = 0
        self.lock = threading.Lock()
    
    def load_data(self):
        """Load JSON data from file"""
        try:
            if os.path.exists(DATA_FILE):
                with open(DATA_FILE, 'r') as f:
                    return json.load(f)
        except Exception as e:
            print(f"Error loading data: {e}")
        return None
    
    def load_csv_data(self):
        """Load CSV data for charts"""
        try:
            if os.path.exists(CSV_FILE):
                data = []
                with open(CSV_FILE, 'r') as f:
                    reader = csv.DictReader(f)
                    for row in reader:
                        data.append(row)
                return data
        except Exception as e:
            print(f"Error loading CSV: {e}")
        return []
    
    def get_data(self):
        """Get current cached data"""
        with self.lock:
            # Reload if file was modified
            if time.time() - self.last_update > 1:
                self.data = self.load_data()
                self.csv_data = self.load_csv_data()
                self.last_update = time.time()
            return self.data, self.csv_data

cache = SimulationDataCache()

@app.route('/')
def index():
    """Serve dashboard HTML"""
    return render_template('dashboard.html')

@app.route('/api/status')
def api_status():
    """Get current building status"""
    data, _ = cache.get_data()
    if not data:
        return jsonify({'error': 'No data available'}), 404
    
    metadata = data.get('metadata', {})
    snapshots = data.get('snapshots', [])
    
    if not snapshots:
        return jsonify({'error': 'No snapshots available'}), 404
    
    current = snapshots[-1]
    return jsonify({
        'timestamp': current.get('timestamp', 0),
        'occupants': current.get('occupants', 0),
        'avg_temperature': round(float(current.get('avg_temperature', 0)), 2),
        'energy_consumption_w': round(float(current.get('energy_consumption_w', 0)), 2),
        'battery_percentage': round(float(current.get('battery_percentage', 0)), 2),
        'security_level': int(current.get('security_level', 0)),
        'emergency_events': int(current.get('emergency_events', 0)),
        'total_snapshots': len(snapshots),
        'duration': round(metadata.get('duration_seconds', 0), 2)
    })

@app.route('/api/history')
def api_history():
    """Get historical data for charts"""
    _, csv_data = cache.get_data()
    
    if not csv_data:
        return jsonify({'error': 'No data available'}), 404
    
    # Limit to last 500 data points for performance
    data = csv_data[-500:]
    
    return jsonify({
        'timestamps': [float(row['Timestamp']) for row in data],
        'occupants': [int(row['Occupants']) for row in data],
        'temperatures': [float(row['AvgTemperature']) for row in data],
        'energy': [float(row['EnergyConsumption']) for row in data],
        'battery': [float(row['BatteryPercentage']) for row in data],
        'security': [int(row['SecurityLevel']) for row in data],
    })

@app.route('/api/heatmap/<map_type>')
def api_heatmap(map_type):
    """Get heatmap image"""
    map_files = {
        'temperature': 'temperature_heatmap.ppm',
        'occupancy': 'occupancy_heatmap.ppm',
        'energy': 'energy_heatmap.ppm'
    }
    
    if map_type not in map_files:
        return jsonify({'error': 'Invalid map type'}), 400
    
    file_path = map_files[map_type]
    if os.path.exists(file_path):
        return send_file(file_path, mimetype='image/x-portable-pixmap')
    
    return jsonify({'error': 'Heatmap not found'}), 404

@app.route('/api/events')
def api_events():
    """Get event log"""
    data, _ = cache.get_data()
    if not data:
        return jsonify({'error': 'No data available'}), 404
    
    events = data.get('events', [])
    return jsonify({
        'events': events[-50:]  # Last 50 events
    })

@app.route('/api/stats')
def api_stats():
    """Get summary statistics"""
    _, csv_data = cache.get_data()
    
    if not csv_data:
        return jsonify({'error': 'No data available'}), 404
    
    data = csv_data
    
    if not data:
        return jsonify({'error': 'No data available'}), 404
    
    occupants = [int(row['Occupants']) for row in data]
    temps = [float(row['AvgTemperature']) for row in data]
    energy = [float(row['EnergyConsumption']) for row in data]
    battery = [float(row['BatteryPercentage']) for row in data]
    
    return jsonify({
        'occupants': {
            'current': occupants[-1] if occupants else 0,
            'avg': sum(occupants) / len(occupants) if occupants else 0,
            'max': max(occupants) if occupants else 0,
        },
        'temperature': {
            'current': round(temps[-1], 2) if temps else 0,
            'avg': round(sum(temps) / len(temps), 2) if temps else 0,
            'min': round(min(temps), 2) if temps else 0,
            'max': round(max(temps), 2) if temps else 0,
        },
        'energy': {
            'current': round(energy[-1], 2) if energy else 0,
            'avg': round(sum(energy) / len(energy), 2) if energy else 0,
            'max': round(max(energy), 2) if energy else 0,
        },
        'battery': {
            'current': round(battery[-1], 2) if battery else 0,
            'min': round(min(battery), 2) if battery else 0,
        }
    })

@app.route('/api/occupants')
def api_occupants():
    """Get all occupants and their current locations"""
    try:
        occ_file = os.path.join(SIMULATION_DATA_DIR, 'occupants.json')
        if os.path.exists(occ_file):
            with open(occ_file, 'r') as f:
                return jsonify(json.load(f))
    except Exception as e:
        print(f"Error loading occupants: {e}")
    
    return jsonify({'error': 'No occupant data available'}), 404

@app.route('/api/building')
def api_building():
    """Get building structure and layout"""
    data, _ = cache.get_data()
    if not data:
        return jsonify({'error': 'No data available'}), 404
    
    # For now, return a standard office building layout
    # In a real system, this would come from the C++ simulation directly
    building = {
        'name': 'Sky Tower Office Complex',
        'address': '123 Tech Street',
        'type': 'COMMERCIAL',
        'floors': 5,
        'rooms_per_floor': 8,
        'layout': generate_building_layout()
    }
    
    return jsonify(building)

@app.route('/api/floor/<int:floor_number>')
def api_floor(floor_number):
    """Get floor layout with room status and occupants"""
    _, csv_data = cache.get_data()
    
    if not csv_data:
        return jsonify({'error': 'No data available'}), 404
    
    # Load occupant positions if available
    occupants = {}
    try:
        occ_file = os.path.join(SIMULATION_DATA_DIR, 'occupants.json')
        if os.path.exists(occ_file):
            with open(occ_file, 'r') as f:
                occ_data = json.load(f)
                # Index occupants by floor and room
                for occ in occ_data.get('occupants', []):
                    if occ['floor'] == floor_number:
                        room_id = occ['room']
                        if room_id not in occupants:
                            occupants[room_id] = []
                        occupants[room_id].append(occ)
    except Exception as e:
        print(f"Error loading occupants: {e}")
    
    # Generate room layout for this floor
    rooms = []
    for room_id in range(8):
        # Dynamic occupancy based on occupant positions
        room_occupants = occupants.get(room_id, [])
        room_occupancy = len(room_occupants)
        
        room = {
            'id': room_id,
            'floor': floor_number,
            'name': f'Room {floor_number}-{room_id}',
            'position': {'x': room_id * 12, 'y': 0},
            'size': {'width': 10, 'height': 8},
            'type': ['OFFICE', 'CONFERENCE', 'BATHROOM', 'KITCHEN', 'STORAGE', 'LOBBY', 'STAIRWELL', 'MECHANICAL'][room_id % 8],
            'occupants': [
                {
                    'id': occ['id'],
                    'name': occ['name'],
                    'type': ['RESIDENT', 'STAFF', 'SECURITY', 'MAINTENANCE', 'VISITOR'][occ['type']],
                    'status': occ['status']
                } for occ in room_occupants
            ],
            'status': {
                'temperature': 20.0 + (room_id * 0.1) + (room_occupancy * 0.2),
                'occupancy': room_occupancy,
                'capacity': 5,
                'lights': room_id % 3 == 0 or room_occupancy > 0,
                'hvac': True,
                'security_camera': room_id % 3 == 0,
                'energy_consumption': 100 + (room_id * 50) + (room_occupancy * 30)
            }
        }
        rooms.append(room)
    
    return jsonify({
        'floor': floor_number,
        'name': f'Floor {floor_number}',
        'rooms': rooms,
        'occupants_on_floor': sum(len(occupants.get(i, [])) for i in range(8)),
        'avg_temperature': sum(r['status']['temperature'] for r in rooms) / len(rooms)
    })

def generate_building_layout():
    """Generate a standard building layout"""
    return {
        'grid_width': 96,
        'grid_height': 24,
        'floors': [
            {
                'number': i,
                'name': f'Floor {i}',
                'rooms': 8
            } for i in range(5)
        ]
    }

@app.errorhandler(404)
def not_found(error):
    return jsonify({'error': 'Not found'}), 404

@app.errorhandler(500)
def server_error(error):
    return jsonify({'error': 'Server error'}), 500

if __name__ == '__main__':
    print("Building Simulation Web Dashboard")
    print("=" * 50)
    print(f"Data directory: {os.path.abspath(SIMULATION_DATA_DIR)}")
    print(f"Server starting at: http://localhost:5000")
    print(f"Dashboard: http://localhost:5000")
    print(f"API: http://localhost:5000/api/status")
    print("=" * 50)
    print("\nMake sure the simulation is running in another terminal:")
    print("  ./build/bin/building_simulation")
    print("\nPress Ctrl+C to stop the dashboard\n")
    
    app.run(debug=True, host='0.0.0.0', port=5000, use_reloader=False)
