#!/bin/bash

# Build script for Bridge and Torch Simulator on Linux/macOS
# This script automates the build process using CMake

echo "========================================"
echo "Bridge and Torch Simulator Build Script"
echo "========================================"
echo

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if CMake is available
if ! command -v cmake &> /dev/null; then
    print_error "CMake is not installed or not in PATH"
    echo "Please install CMake:"
    echo "  Ubuntu/Debian: sudo apt install cmake"
    echo "  Fedora/CentOS: sudo dnf install cmake"
    echo "  macOS: brew install cmake"
    exit 1
fi

print_status "Found CMake version: $(cmake --version | head -n1)"

# Check if Qt6 is available
if ! command -v qmake6 &> /dev/null && ! command -v qmake &> /dev/null; then
    print_warning "Qt6 qmake not found in PATH"
    print_status "Proceeding with CMake auto-detection..."
else
    if command -v qmake6 &> /dev/null; then
        QT_VERSION=$(qmake6 -query QT_VERSION)
    else
        QT_VERSION=$(qmake -query QT_VERSION)
    fi
    print_status "Found Qt version: $QT_VERSION"
fi

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    print_status "Creating build directory..."
    mkdir build
fi

# Navigate to build directory
cd build

# Configure the project
print_status "Configuring project with CMake..."
if cmake -DCMAKE_BUILD_TYPE=Release ..; then
    print_success "CMake configuration completed"
else
    print_error "CMake configuration failed"
    print_error "Make sure Qt6 is installed and accessible"
    echo
    echo "Installation commands:"
    echo "  Ubuntu/Debian: sudo apt install qt6-base-dev qt6-tools-dev"
    echo "  Fedora/CentOS: sudo dnf install qt6-qtbase-devel qt6-qttools-devel"
    echo "  macOS: brew install qt6"
    exit 1
fi

# Build the project
echo
print_status "Building project..."
if make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4); then
    print_success "Build completed successfully!"
else
    print_error "Build failed"
    exit 1
fi

# Success message
echo
echo "========================================"
print_success "BUILD SUCCESSFUL!"
echo "========================================"
echo
print_status "The executable is located at:"
echo "  $(pwd)/BridgeAndTorchSimulator"
echo
print_status "To run the application:"
echo "  cd build"
echo "  ./BridgeAndTorchSimulator"
echo

# Ask if user wants to run the application
read -p "Do you want to run the application now? (y/n): " -r
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo
    print_status "Starting Bridge and Torch Simulator..."
    if [ -f "BridgeAndTorchSimulator" ]; then
        ./BridgeAndTorchSimulator
    else
        print_error "Executable not found"
        exit 1
    fi
fi