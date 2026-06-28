#!/bin/bash
# Build script for HyperUI framework
set -e

TARGET="${1:-x86_64}"
BUILD_DIR="build/${TARGET}"

echo "[*] Building HyperUI for ${TARGET}..."

mkdir -p "${BUILD_DIR}"
cmake -S . -B "${BUILD_DIR}" \
    -DTARGET_ARCH="${TARGET}" \
    -DENABLE_TELEMETRY=ON \
    -DENABLE_HW_ACCEL=ON

cmake --build "${BUILD_DIR}" -j$(nproc)

# Run telemetry integration tests
if [ -f "${BUILD_DIR}/test_htelemetry" ]; then
    "${BUILD_DIR}/test_htelemetry" --quick
fi

echo "[+] Build complete: ${BUILD_DIR}/libhyperui.so"
