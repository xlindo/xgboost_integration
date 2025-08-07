# XGBoost Static Library Integration Project

[![CMake](https://img.shields.io/badge/CMake-3.18+-blue.svg)](https://cmake.org/)
[![C++](https://img.shields.io/badge/C++-14-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-Apache%202.0-green.svg)](https://opensource.org/licenses/Apache-2.0)

**Author:** hi[at]xlindo.com

This project demonstrates how to compile XGBoost as a static library and integrate it into C++ applications. It provides an optimized build configuration that focuses on creating a lightweight, self-contained XGBoost static library suitable for production deployment.

## Features

- 🚀 **Optimized Static Build**: Minimal dependencies with static linking
- 🔧 **Simplified Configuration**: Pre-configured CMake setup with sensible defaults
- 📦 **Easy Integration**: Ready-to-use static library with proper header installation
- 🎯 **Production Ready**: Release-optimized build with OpenMP support
- 🛠️ **Cross-Platform**: Works on Linux, macOS, and Windows
- 📝 **Complete Example**: Functional C++ example demonstrating XGBoost C API usage

## Prerequisites

Before building, ensure you have the following installed:

- **C++ Compiler**: GCC 8.1+, Clang 9.0+, or MSVC 2019+
- **CMake**: Version 3.18 or higher
- **Make**: GNU Make or compatible build system
- **Git**: For cloning submodules (if needed)
- **OpenMP**: Optional but recommended for parallel processing

### Platform-Specific Notes

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake git libgomp1
```

**macOS:**
```bash
brew install cmake git libomp
```

**Windows:**
- Visual Studio 2019 or later with C++ development tools
- CMake (can be installed via Visual Studio Installer)

## Project Structure

```text
xgboost_integration/
├── CMakeLists.txt          # Main build configuration file
├── build.sh               # Automated build script
├── main.cpp               # Example main program
├── xgboost/               # XGBoost source code subdirectory
└── build/                 # Build output directory
    └── install/           # Installation directory
        ├── bin/           # Executable files
        ├── lib/           # Static library files
        └── include/       # Header files
```

## Optimized Build Options

The CMakeLists.txt in this project has been optimized with the following build options:

### Core Options

- `BUILD_STATIC_LIB=ON` - Build static library
- `CMAKE_BUILD_TYPE=Release` - Release version optimization
- `CMAKE_CXX_STANDARD=14` - Use C++14 standard
- `CMAKE_POSITION_INDEPENDENT_CODE=ON` - Position independent code

### Performance Optimization

- `USE_OPENMP=ON` - Enable OpenMP parallel support
- `ENABLE_ALL_WARNINGS=OFF` - Disable all warnings to speed up compilation

### Disabled Features (Simplified Build)

- `USE_CUDA=OFF` - Disable GPU support
- `JVM_BINDINGS=OFF` - Disable Java bindings
- `R_LIB=OFF` - Disable R language bindings
- `GOOGLE_TEST=OFF` - Disable tests
- `BUILD_DEPRECATED_CLI=OFF` - Disable command line tools
- `PLUGIN_*=OFF` - Disable all plugins

## Quick Start

### 1. Clone and Build

```bash
# Clone the repository with XGBoost submodule
git clone --recursive <your-repo-url>
cd xgboost_integration

# Make build script executable
chmod +x build.sh

# Build the project
./build.sh
```

### 2. Run the Example

```bash
# Run the compiled example
./build/install/bin/main
```

Expected output:

```text
--- Running XGBoost C API Example ---
--- Data loaded into DMatrix ---
--- Booster created ---
--- Training for 1 round ---
--- Training complete ---
--- Predictions ---
Prediction for sample 0: 0.524979
Prediction for sample 1: 0.524979
--- XGBoost C API Example Finished Successfully ---
```

### 3. Build Options

```bash
# Simple build
./build.sh

# Clean and rebuild
./build.sh clean

# Manual build with custom options
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DUSE_OPENMP=ON
make -j$(nproc)
make install
```

### 2. Use Static Library

After compilation, you can integrate the static library into your own projects:

#### CMake Integration

```cmake
# Method 1: Using find_library
find_library(XGBOOST_LIB 
    NAMES xgboost libxgboost
    PATHS ${CMAKE_CURRENT_SOURCE_DIR}/path/to/install/lib
    REQUIRED
)

target_include_directories(your_target PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/path/to/install/include
)

target_link_libraries(your_target PRIVATE ${XGBOOST_LIB})

# Method 2: Direct path specification
target_include_directories(your_target PRIVATE 
    "/path/to/xgboost_integration/build/install/include"
)

target_link_libraries(your_target PRIVATE 
    "/path/to/xgboost_integration/build/install/lib/libxgboost.a"
)

# Don't forget OpenMP if enabled
find_package(OpenMP REQUIRED)
target_link_libraries(your_target PRIVATE OpenMP::OpenMP_CXX)
```

#### Manual Compilation

```bash
# Compile your application
g++ -std=c++14 your_app.cpp \
    -I/path/to/install/include \
    -L/path/to/install/lib \
    -lxgboost -fopenmp \
    -o your_app
```

### 3. Advanced C++ Examples

#### Basic Training and Prediction

```cpp
#include <xgboost/c_api.h>
#include <iostream>
#include <vector>

// Error checking helper
void check_xgb_call(int result) {
    if (result != 0) {
        std::cerr << "XGBoost Error: " << XGBGetLastError() << std::endl;
        exit(1);
    }
}

int main() {
    // Training data: 4 samples, 2 features each
    std::vector<float> train_data = {
        1.0f, 2.0f,   // sample 1
        1.5f, 2.5f,   // sample 2
        10.0f, 12.0f, // sample 3
        11.0f, 13.0f  // sample 4
    };
    std::vector<float> train_labels = {0.0f, 0.0f, 1.0f, 1.0f};
    
    // Create training matrix
    DMatrixHandle dtrain;
    check_xgb_call(XGDMatrixCreateFromMat(
        train_data.data(), 4, 2, -1, &dtrain));
    check_xgb_call(XGDMatrixSetFloatInfo(
        dtrain, "label", train_labels.data(), train_labels.size()));
    
    // Create booster
    BoosterHandle booster;
    DMatrixHandle cache[] = {dtrain};
    check_xgb_call(XGBoosterCreate(cache, 1, &booster));
    
    // Set parameters
    check_xgb_call(XGBoosterSetParam(booster, "objective", "binary:logistic"));
    check_xgb_call(XGBoosterSetParam(booster, "max_depth", "3"));
    check_xgb_call(XGBoosterSetParam(booster, "eta", "0.1"));
    check_xgb_call(XGBoosterSetParam(booster, "silent", "1"));
    
    // Train for 10 rounds
    for (int iter = 0; iter < 10; ++iter) {
        check_xgb_call(XGBoosterUpdateOneIter(booster, iter, dtrain));
    }
    
    // Make predictions on training data
    bst_ulong out_len;
    const float* out_result;
    check_xgb_call(XGBoosterPredict(
        booster, dtrain, 0, 0, 0, &out_len, &out_result));
    
    std::cout << "Predictions:" << std::endl;
    for (bst_ulong i = 0; i < out_len; ++i) {
        std::cout << "Sample " << i << ": " << out_result[i] << std::endl;
    }
    
    // Cleanup
    check_xgb_call(XGBoosterFree(booster));
    check_xgb_call(XGDMatrixFree(dtrain));
    
    return 0;
}
```

#### Model Persistence

```cpp
// Save model
check_xgb_call(XGBoosterSaveModel(booster, "model.bin"));

// Load model
BoosterHandle loaded_booster;
check_xgb_call(XGBoosterCreate(nullptr, 0, &loaded_booster));
check_xgb_call(XGBoosterLoadModel(loaded_booster, "model.bin"));
```

## Build Output

After a successful build, you will find the following structure in the `build/install/` directory:

```text
build/install/
├── bin/
│   └── main                    # Example executable
├── lib/
│   ├── libxgboost.a           # XGBoost static library
│   └── xgboost.pc             # pkg-config file
└── include/
    ├── xgboost/               # XGBoost headers
    │   ├── c_api.h            # Main C API header
    │   ├── data.h             # Data structures
    │   └── ...                # Other XGBoost headers
    └── dmlc/                  # DMLC-Core headers
        ├── base.h
        ├── logging.h
        └── ...
```

### Key Files

- **`lib/libxgboost.a`**: The main static library (~15-30MB)
- **`include/xgboost/c_api.h`**: Primary header for C/C++ integration
- **`bin/main`**: Compiled example demonstrating basic usage
- **`lib/xgboost.pc`**: pkg-config file for easy integration

## Compiler Requirements

- GCC 8.1+ or Clang 9.0+
- CMake 3.18+
- OpenMP support (optional but recommended)

## Troubleshooting

### Common Issues

1. **Compilation Errors**
   ```bash
   # Check compiler version
   gcc --version  # Should be 8.1+
   clang --version  # Should be 9.0+
   
   # On older systems, install newer compiler
   sudo apt-get install gcc-9 g++-9  # Ubuntu
   export CC=gcc-9 CXX=g++-9
   ```

2. **CMake Version Issues**
   ```bash
   # Check CMake version
   cmake --version  # Should be 3.18+
   
   # Install newer CMake if needed
   pip install cmake --upgrade
   ```

3. **OpenMP Linking Errors**
   ```bash
   # Disable OpenMP if causing issues
   ./build.sh
   cd build
   cmake .. -DUSE_OPENMP=OFF
   make -j$(nproc)
   make install
   ```

4. **Missing Dependencies**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install build-essential cmake git
   
   # CentOS/RHEL
   sudo yum groupinstall "Development Tools"
   sudo yum install cmake3 git
   ```

5. **Submodule Issues**
   ```bash
   # Initialize/update XGBoost submodule
   git submodule init
   git submodule update --recursive
   ```

### Build Flags and Options

| Option | Default | Description |
|--------|---------|-------------|
| `CMAKE_BUILD_TYPE` | `Release` | Build configuration (Debug/Release) |
| `BUILD_STATIC_LIB` | `ON` | Build static library |
| `USE_OPENMP` | `ON` | Enable OpenMP parallelization |
| `USE_CUDA` | `OFF` | Enable GPU support |
| `CMAKE_CXX_STANDARD` | `14` | C++ standard version |

## Advanced Usage

### Performance Tuning

```bash
# For maximum performance (Release + optimizations)
cd build
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_FLAGS="-O3 -march=native" \
    -DUSE_OPENMP=ON
make -j$(nproc)
```

### Debug Build

```bash
# For debugging purposes
cd build
cmake .. \
    -DCMAKE_BUILD_TYPE=Debug \
    -DUSE_DEBUG_OUTPUT=ON \
    -DLOG_CAPI_INVOCATION=ON
make -j$(nproc)
```

### Cross-Platform Considerations

**Windows (MSVC):**
```cmd
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
cmake --install . --config Release
```

**macOS (with Homebrew):**
```bash
# Install dependencies
brew install cmake libomp

# Build with proper OpenMP paths
export LDFLAGS="-L$(brew --prefix libomp)/lib"
export CPPFLAGS="-I$(brew --prefix libomp)/include"
./build.sh
```

## License

This project is licensed under the Apache License 2.0. See the [LICENSE](LICENSE) file for details.

Copyright (c) hi[at]xlindo.com

## Acknowledgments

- [XGBoost Team](https://github.com/dmlc/xgboost) for the excellent gradient boosting library
- [DMLC](https://github.com/dmlc) for the underlying infrastructure
- Contributors to this integration project

## Support

If you encounter issues:

1. Check the [Troubleshooting](#troubleshooting) section
2. Search existing [GitHub Issues](https://github.com/dmlc/xgboost/issues)
3. Create a new issue with:
   - Your platform and compiler version
   - CMake version
   - Complete error messages
   - Steps to reproduce

---

**Note**: This is a community-maintained integration project. For XGBoost-specific issues, please refer to the [official XGBoost repository](https://github.com/dmlc/xgboost).
