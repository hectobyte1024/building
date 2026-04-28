#!/bin/bash

# Building Simulation - Quick Start Script
# Starts both the C++ simulation and Python web dashboard

set -e

BUILDING_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$BUILDING_DIR"

echo "🏢 Building Simulation - Quick Start"
echo "===================================="
echo ""
echo "This script will start both the simulation and web dashboard."
echo ""

# Check if C++ binary exists
if [ ! -f "build/bin/building_simulation" ]; then
    echo "❌ Error: C++ simulation not built"
    echo "   Run: cd $BUILDING_DIR && mkdir -p build && cd build && cmake .. && make"
    exit 1
fi

# Activate virtual environment if it exists
if [ -d "venv" ]; then
    source venv/bin/activate
    echo "✓ Virtual environment activated"
else
    echo "⚠️  Virtual environment not found. Run: python3 -m venv venv"
    exit 1
fi

# Check if Flask is installed
if ! python3 -c "import flask" 2>/dev/null; then
    echo "❌ Flask not installed"
    echo "   Run: pip install flask flask-cors"
    exit 1
fi

echo ""
echo "📋 Setup Instructions:"
echo "1. Open TWO terminal windows (or tabs)"
echo ""
echo "   Terminal 1 - Run the C++ Simulation:"
echo "   $ cd $BUILDING_DIR"
echo "   $ ./build/bin/building_simulation"
echo ""
echo "   Terminal 2 - Run the Web Dashboard:"
echo "   $ cd $BUILDING_DIR"
echo "   $ source venv/bin/activate"
echo "   $ python3 web_dashboard.py"
echo ""
echo "3. Open in your browser:"
echo "   http://localhost:5000"
echo ""
echo "================================"
echo "Quick Start - Automatic Mode (Experimental)"
echo ""
read -p "Start simulation in background? (y/n) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    # Start simulation in background
    ./build/bin/building_simulation > /tmp/simulation.log 2>&1 &
    SIM_PID=$!
    echo "✓ Simulation started (PID: $SIM_PID)"
    echo "  Log: tail -f /tmp/simulation.log"
    
    # Give simulation time to create initial data
    echo "⏳ Waiting for simulation data..."
    sleep 3
    
    # Start dashboard
    echo ""
    echo "🌐 Starting web dashboard at http://localhost:5000"
    echo ""
    python3 web_dashboard.py
    
    # Cleanup
    echo ""
    echo "Stopping simulation..."
    kill $SIM_PID 2>/dev/null || true
fi
