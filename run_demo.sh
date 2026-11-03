#!/usr/bin/env bash
set -e

# ==============================================================================
# LASC: Linear Algebra Library for Secure Computation
# Quick Start / Demo Runner Script
# ==============================================================================

PORT="${1:-8080}"
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "===================================================================="
echo "    LASC: LINEAR ALGEBRA LIBRARY FOR SECURE COMPUTATION"
echo "    Layman Simulation & Multi-Laptop Zero-Knowledge Platform"
echo "===================================================================="
echo ""

# 1. Build C++ Library, Examples, CLI and Run Tests
echo "[Step 1/2] Building C++ Library and Executing Full Test Suite..."
mkdir -p "${PROJECT_DIR}/build"
cd "${PROJECT_DIR}/build"
cmake .. -DCMAKE_BUILD_TYPE=Release > /dev/null
make -j4 > /dev/null
echo "           Running unit tests via CTest..."
ctest --output-on-failure
cd "${PROJECT_DIR}"
echo "[✓] C++ Library compiled and all 8/8 tests verified successfully!"
echo ""

# Check if port is already in use by a previous Python server instance
TARGET_PID=$(lsof -ti :"$PORT" 2>/dev/null || true)
if [ -n "$TARGET_PID" ]; then
    CMD=$(ps -p "$TARGET_PID" -o comm= 2>/dev/null || true)
    if [[ "$CMD" =~ "Python" || "$CMD" =~ "python" ]]; then
        echo "[!] Stopping previous server process on port $PORT (PID $TARGET_PID)..."
        kill -9 "$TARGET_PID" 2>/dev/null || true
        sleep 1
    fi
fi

# 2. Launch Network Server & Interactive Web UI
echo "[Step 2/2] Launching Multi-Laptop Server & Layman Interface on port ${PORT}..."
exec python3 "${PROJECT_DIR}/network/server.py" "${PORT}"
