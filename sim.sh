#!/bin/bash
set -e

cd "$(dirname "$0")"

if [ "$1" = "app" ]; then
    ./build/NodeMonitor
else
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel $(nproc)
    echo "Build complete: ./build/NodeMonitor"
fi
