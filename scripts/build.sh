#!/bin/bash
set -e

echo "Building LowLatencyMatchingEngine..."
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

echo "Build complete."
echo "To run unit tests: cd build && ctest"
echo "To run benchmark: ./build/llme_benchmark"
