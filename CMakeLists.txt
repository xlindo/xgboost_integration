cmake_minimum_required(VERSION 3.18)
project(XGBoostIntegration CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type to Release for optimal performance
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Set install prefix to "install" folder under current build directory
set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_BINARY_DIR}/install" CACHE PATH "Installation directory" FORCE)
message(STATUS "Installation directory: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

#===========================================
# XGBoost Build Options - Focus on Static Library
#===========================================

# Core build options
set(BUILD_STATIC_LIB ON CACHE BOOL "Build static library" FORCE)
set(CMAKE_POSITION_INDEPENDENT_CODE ON CACHE BOOL "Position independent code" FORCE)

# Disable unnecessary features to reduce build time and dependencies
set(USE_CUDA OFF CACHE BOOL "Build with GPU acceleration" FORCE)
set(USE_NCCL OFF CACHE BOOL "Build with NCCL" FORCE)
set(USE_NVCOMP OFF CACHE BOOL "Build with nvcomp" FORCE)
set(BUILD_DEPRECATED_CLI OFF CACHE BOOL "Build deprecated CLI" FORCE)

# Disable language bindings
set(JVM_BINDINGS OFF CACHE BOOL "Build JVM bindings" FORCE)
set(R_LIB OFF CACHE BOOL "Build R library" FORCE)

# Disable tests and documentation
set(GOOGLE_TEST OFF CACHE BOOL "Build google tests" FORCE)
set(USE_DMLC_GTEST OFF CACHE BOOL "Use dmlc google tests" FORCE)
set(BUILD_C_DOC OFF CACHE BOOL "Build C API documentation" FORCE)

# Disable plugins
set(PLUGIN_RMM OFF CACHE BOOL "Build with RMM plugin" FORCE)
set(PLUGIN_FEDERATED OFF CACHE BOOL "Build with Federated Learning" FORCE)
set(PLUGIN_SYCL OFF CACHE BOOL "Build with SYCL plugin" FORCE)

# Performance and debug options
set(USE_OPENMP ON CACHE BOOL "Build with OpenMP support" FORCE)
set(USE_DEBUG_OUTPUT OFF CACHE BOOL "Dump debug output" FORCE)
set(LOG_CAPI_INVOCATION OFF CACHE BOOL "Log C API calls" FORCE)
set(HIDE_CXX_SYMBOLS OFF CACHE BOOL "Hide C++ symbols" FORCE)

# Compiler optimization options
set(ENABLE_ALL_WARNINGS OFF CACHE BOOL "Enable all warnings" FORCE)
set(FORCE_COLORED_OUTPUT ON CACHE BOOL "Force colored output" FORCE)

# Other build options
set(ADD_PKGCONFIG ON CACHE BOOL "Add pkg-config file" FORCE)
set(KEEP_BUILD_ARTIFACTS_IN_BINARY_DIR OFF CACHE BOOL "Keep artifacts in binary dir" FORCE)

#===========================================
# Add XGBoost Subdirectory
#===========================================
message(STATUS "Adding XGBoost subdirectory...")
add_subdirectory(xgboost)

#===========================================
# Build Main Program
#===========================================
add_executable(main main.cpp)

# Set compile features
target_compile_features(main PRIVATE cxx_std_14)

# Add include directories
target_include_directories(main PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/xgboost/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/xgboost/dmlc-core/include"
)

# Link XGBoost static library
target_link_libraries(main PRIVATE xgboost)

# If OpenMP is enabled, ensure OpenMP library is linked
if(USE_OPENMP)
    find_package(OpenMP)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(main PRIVATE OpenMP::OpenMP_CXX)
        message(STATUS "OpenMP found and linked")
    endif()
endif()

#===========================================
# Installation Configuration
#===========================================
# Install main program
install(TARGETS main 
    RUNTIME DESTINATION bin
    COMPONENT Applications
)

# Install XGBoost static library and headers
install(TARGETS xgboost 
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    PUBLIC_HEADER DESTINATION include
    COMPONENT Libraries
)

# Install header files
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/xgboost/include/"
    DESTINATION include
    COMPONENT Headers
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# Install dmlc-core header files
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/xgboost/dmlc-core/include/"
    DESTINATION include
    COMPONENT Headers
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# Create simple build summary
message(STATUS "====================================")
message(STATUS "XGBoost Integration Build Summary")
message(STATUS "====================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Static library: ${BUILD_STATIC_LIB}")
message(STATUS "OpenMP: ${USE_OPENMP}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "====================================")
