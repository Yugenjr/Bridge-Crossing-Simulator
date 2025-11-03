# CMakeLists.txt for Bridge and Torch Simulator
# Minimum CMake version required
cmake_minimum_required(VERSION 3.16)

# Project name and version
project(BridgeAndTorchSimulator VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable debug information in Debug mode
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
endif()

# Find required Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Ensure Qt6 MOC (Meta-Object Compiler) is available for Q_OBJECT classes
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Person.cpp
    src/Bridge.cpp
    src/BridgeSolver.cpp
    src/MainWindow.cpp
)

# Header files
set(HEADERS
    include/Person.h
    include/Bridge.h
    include/BridgeSolver.h
    include/MainWindow.h
)

# Create executable
add_executable(BridgeAndTorchSimulator ${SOURCES} ${HEADERS})

# Link Qt6 libraries
target_link_libraries(BridgeAndTorchSimulator 
    Qt6::Core 
    Qt6::Widgets
)

# Platform-specific settings
if(WIN32)
    # Windows-specific settings
    set_target_properties(BridgeAndTorchSimulator PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
    
    # Set the executable icon (if you have one)
    # set_target_properties(BridgeAndTorchSimulator PROPERTIES
    #     RESOURCE "resources/app.rc"
    # )
endif()

if(UNIX AND NOT APPLE)
    # Linux-specific settings
    set_target_properties(BridgeAndTorchSimulator PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endif()

if(APPLE)
    # macOS-specific settings
    set_target_properties(BridgeAndTorchSimulator PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/resources/Info.plist
    )
endif()

# Compiler-specific warnings and optimizations
if(MSVC)
    # Microsoft Visual C++ compiler options
    target_compile_options(BridgeAndTorchSimulator PRIVATE 
        /W4           # Warning level 4
        /WX-          # Don't treat warnings as errors
        /permissive-  # Disable non-conforming code
    )
    
    # Release optimizations
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(BridgeAndTorchSimulator PRIVATE /O2)
    endif()
else()
    # GCC/Clang compiler options
    target_compile_options(BridgeAndTorchSimulator PRIVATE 
        -Wall         # Enable most warnings
        -Wextra       # Enable extra warnings
        -Wpedantic    # Enable pedantic warnings
        -Wno-unused-parameter  # Disable unused parameter warnings
    )
    
    # Release optimizations
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(BridgeAndTorchSimulator PRIVATE -O3)
    endif()
endif()

# Install target (optional)
install(TARGETS BridgeAndTorchSimulator
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)

# Package configuration (optional)
set(CPACK_PACKAGE_NAME "Bridge and Torch Simulator")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A simulation of the classic Bridge and Torch problem")
set(CPACK_PACKAGE_VENDOR "DAA Project")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop")
else()
    set(CPACK_GENERATOR "DEB")
endif()

include(CPack)

# Print configuration summary
message(STATUS "")
message(STATUS "Bridge and Torch Simulator Configuration Summary:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt6 version: ${Qt6_VERSION}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "")