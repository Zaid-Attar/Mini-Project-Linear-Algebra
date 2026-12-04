#!/usr/bin/env bash
set -e

# ==============================================================================
# LASC Web Demonstration Launcher
# Cross-Bank Privacy-Preserving Fraud-Risk Analysis
# ==============================================================================

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BACKEND_BIN="${ROOT_DIR}/backend/build/lasc_demo_backend"
FRONTEND_DIR="${ROOT_DIR}/frontend"

echo "===================================================================="
echo "    STARTING LASC PRIVACY-PRESERVING FRAUD DEMONSTRATION PLATFORM    "
echo "===================================================================="

# 1. Build C++ Backend if not built
if [ ! -f "${BACKEND_BIN}" ]; then
  echo "[1/3] Building C++ backend..."
  mkdir -p "${ROOT_DIR}/backend/build"
  (cd "${ROOT_DIR}/backend/build" && cmake .. && make -j4)
else
  echo "[1/3] C++ backend binary found at ${BACKEND_BIN}"
fi

# 2. Run backend test suite
echo "[2/3] Verifying C++ test suite..."
"${ROOT_DIR}/backend/build/lasc_demo_tests"

# 3. Start C++ REST API in background
echo "[3/3] Starting C++ REST API on http://127.0.0.1:8080..."
"${BACKEND_BIN}" --port 8080 --host 0.0.0.0 &
BACKEND_PID=$!

cleanup() {
  echo ""
  echo "Shutting down servers..."
  kill "${BACKEND_PID}" 2>/dev/null || true
  exit 0
}
trap cleanup SIGINT SIGTERM EXIT

# 4. Start Vite Dev Server
echo "Starting Vite Frontend on http://localhost:3000..."
npm --prefix "${FRONTEND_DIR}" run dev
