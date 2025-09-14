#!/bin/bash

echo "🗡️  Dark Fantasy RPG Launcher 🗡️"
echo "================================="
echo ""

# Check if build directory exists
if [ ! -d "build" ]; then
    echo "📁 Creating build directory..."
    mkdir build
fi

cd build

# Check if executable exists
if [ ! -f "dark-fantasy-rpg-frontend" ]; then
    echo "🔨 Building the game..."
    cmake .. && make
    
    if [ $? -ne 0 ]; then
        echo "❌ Build failed! Please check the error messages above."
        exit 1
    fi
fi

echo "🚀 Launching Dark Fantasy RPG..."
echo ""
echo "Controls:"
echo "  WASD/Arrow Keys - Move"
echo "  Mouse - Aim weapon"
echo "  Left Click - Attack"
echo "  R - Restart (when dead)"
echo ""
echo "⚠️  WARNING: Do NOT attack the GREEN allies or you'll be executed!"
echo ""
echo "Starting game in 3 seconds..."
sleep 1
echo "2..."
sleep 1
echo "1..."
sleep 1
echo "🎮 Game starting!"
echo ""

# Launch the game
./dark-fantasy-rpg-frontend
