#!/bin/bash

set -e

echo "🧹 Cleaning up old build directory..."
rm -rf build

echo "🔨 Creating new build directory..."
mkdir build

echo "📂 Entering build directory..."
cd build

echo "⚙️  Running CMake..."
cmake ..

echo "🚀 Compiling..."
make

echo "✅ Build success! Executable is ready."
