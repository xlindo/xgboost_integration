#!/bin/bash

# XGBoost Static Library Build Script
# This script compiles XGBoost as a static library and installs it to the install directory

# Exit immediately if an error occurs
set -e

echo "======================================"
echo "XGBoost Static Library Build Script"
echo "======================================"

# Create build directory
BUILD_DIR=build
INSTALL_DIR="$BUILD_DIR/install"

# Clean previous build (optional)
if [ "$1" = "clean" ]; then
    echo "Cleaning previous build directory..."
    rm -rf $BUILD_DIR
fi

echo "Creating build directory: $BUILD_DIR"
mkdir -p $BUILD_DIR
cd $BUILD_DIR

# Configure project with CMake - explicitly set key options
echo "Configuring CMake (optimized for static library build)..."
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_STATIC_LIB=ON \
    -DUSE_OPENMP=ON \
    -DCMAKE_POSITION_INDEPENDENT_CODE=ON

# Build project
echo "Starting compilation (using $(nproc) parallel jobs)..."
make -j$(nproc)

# Install project
echo "Installing to $INSTALL_DIR..."
make install

echo "======================================"
echo "Build and installation completed successfully!"
echo "======================================"
echo "Executable location: ./install/bin/"
echo "XGBoost static library location: ./install/lib/"
echo "Header files location: ./install/include/"
echo "======================================"

# Display build results summary
echo "Build summary:"
if [ -d "./install/lib" ]; then
    echo "Static library files:"
    ls -lh ./install/lib/ | grep -E "\.(a|lib)$" || echo "  (No static library files found)"
fi

if [ -d "./install/bin" ]; then
    echo "Executable files:"
    ls -lh ./install/bin/
fi

echo "Usage: Link ./install/lib/libxgboost.a in other projects"
