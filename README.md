# Bridge and Torch Problem Simulator

A comprehensive C++ application that simulates and solves the classic **Bridge and Torch Problem** using an interactive GUI interface built with Qt6.

## Problem Description

The Bridge and Torch problem is a classic logic puzzle where:
- Up to 4 people need to cross a bridge at night
- The bridge can only hold 2 people at a time
- There is only 1 torch, and it must be carried when crossing
- Each person has a different crossing time
- When 2 people cross together, they move at the speed of the slower person
- The goal is to get everyone across in minimum total time

## Features

### Core Functionality
- ✅ **Optimal Solution Algorithm**: Implements advanced algorithms to find the minimum crossing time
- ✅ **Dynamic Problem Setup**: Support for 1-4 people with customizable crossing times
- ✅ **Multiple Strategy Analysis**: Compares different crossing strategies automatically
- ✅ **Step-by-Step Solution**: Shows the optimal sequence of crossings

### GUI Features
- ✅ **Interactive Interface**: Easy-to-use Qt6-based graphical interface
- ✅ **Visual Animation**: Animated simulation showing people and torch movement
- ✅ **Real-time Controls**: Start, pause, stop, and speed controls for animation
- ✅ **Progress Tracking**: Progress bar and step-by-step information display
- ✅ **Input Validation**: Error handling for invalid inputs
- ✅ **Cross-platform**: Runs on Windows, Linux, and macOS

### Technical Features
- ✅ **Object-Oriented Design**: Clean separation of logic and GUI components
- ✅ **Modern C++17**: Uses modern C++ features and best practices
- ✅ **Comprehensive Documentation**: Detailed code comments and documentation
- ✅ **Memory Management**: Smart pointers and RAII principles
- ✅ **Exception Handling**: Robust error handling throughout the application

## Screenshots

```
┌─────────────────────────────────────────────────────────────┐
│  Bridge and Torch Problem Simulator                        │
├─────────────────┬───────────────────────────────────────────┤
│ Problem Setup   │                                           │
│ ┌─────────────┐ │              Bridge Visualization        │
│ │Num People: 4│ │                                           │
│ │Person A: 2min│ │    [A]  [B]     ═══════════     [C][D]   │
│ │Person B: 4min│ │      🔥         BRIDGE           🔥      │
│ │Person C: 8min│ │   Left Side                  Right Side  │
│ │Person D:16min│ │                                           │
│ │[Generate]   │ │                                           │
│ └─────────────┘ │                                           │
│                 │                                           │
│ Animation       │                                           │
│ [Start][Pause]  │                                           │
│ Speed: ████▒▒▒▒ │                                           │
│                 │                                           │
│ Solution Info   │                                           │
│ Total: 30 min   │                                           │
│ Step 2/7        │                                           │
│ ████████▒▒      │                                           │
└─────────────────┴───────────────────────────────────────────┘
```

## Project Structure

```
BridgeAndTorchSimulator/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── include/                # Header files
│   ├── Person.h           # Person class definition
│   ├── Bridge.h           # Bridge management class
│   ├── BridgeSolver.h     # Solution algorithm implementation
│   └── MainWindow.h       # GUI main window class
├── src/                   # Source files
│   ├── main.cpp           # Application entry point
│   ├── Person.cpp         # Person class implementation
│   ├── Bridge.cpp         # Bridge management implementation
│   ├── BridgeSolver.cpp   # Solution algorithms
│   └── MainWindow.cpp     # GUI implementation
└── resources/             # Resources (future use)
    └── (icons, sounds, etc.)
```

## Algorithm Details

The application implements two optimal strategies and chooses the best one:

### Strategy 1: Two-Fast Method
1. Send the two fastest people across
2. Fastest person returns with torch
3. Send the two slowest people across  
4. Second fastest returns with torch
5. Repeat until all are across

### Strategy 2: Shuttle Method
1. Fastest person crosses with each slower person individually
2. Fastest person returns each time (except the last)

The program automatically selects the strategy that gives the minimum total time.

## Prerequisites

### Required Software
- **CMake** 3.16 or higher
- **Qt6** (Core and Widgets modules)
- **C++17** compatible compiler:
  - Windows: Visual Studio 2019+ or MinGW-w64
  - Linux: GCC 7+ or Clang 5+
  - macOS: Xcode 10+ or Clang 5+

### Installing Qt6

#### Windows
1. Download Qt6 from https://www.qt.io/download
2. Install Qt6 with the Qt Creator IDE
3. Add Qt6 to your PATH or use Qt Creator

#### Linux (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install qt6-base-dev qt6-tools-dev cmake build-essential
```

#### Linux (Fedora/CentOS)
```bash
sudo dnf install qt6-qtbase-devel qt6-qttools-devel cmake gcc-c++
```

#### macOS
```bash
# Using Homebrew
brew install qt6 cmake

# Or download from Qt website
```

## Building the Project

### Method 1: Using CMake (Recommended)

1. **Clone or download the project**
   ```bash
   cd /path/to/your/workspace
   # Project files should be in BridgeAndTorchSimulator/
   ```

2. **Create build directory**
   ```bash
   cd BridgeAndTorchSimulator
   mkdir build
   cd build
   ```

3. **Configure with CMake**
   ```bash
   # For default build
   cmake ..
   
   # For Release build (optimized)
   cmake -DCMAKE_BUILD_TYPE=Release ..
   
   # If Qt6 is not in standard location, specify it:
   cmake -DCMAKE_PREFIX_PATH=/path/to/Qt6 ..
   ```

4. **Build the project**
   ```bash
   # On Windows with Visual Studio
   cmake --build . --config Release
   
   # On Linux/macOS
   make -j4
   
   # Or use cmake build (cross-platform)
   cmake --build . --parallel 4
   ```

5. **Run the application**
   ```bash
   # Windows
   ./Release/BridgeAndTorchSimulator.exe
   
   # Linux/macOS
   ./BridgeAndTorchSimulator
   ```

### Method 2: Using Qt Creator

1. Open Qt Creator
2. File → Open File or Project
3. Select `CMakeLists.txt` from the project directory
4. Configure the project with your preferred kit
5. Build and run the project (Ctrl+R)

### Method 3: Manual Compilation (Advanced)

```bash
# Navigate to project directory
cd BridgeAndTorchSimulator

# Compile all source files
g++ -std=c++17 -I./include -I/path/to/Qt6/include \
    src/*.cpp \
    -L/path/to/Qt6/lib -lQt6Core -lQt6Widgets \
    -o BridgeAndTorchSimulator
```

## Usage Instructions

### 1. Setting Up the Problem
- **Number of People**: Use the spin box to select 1-4 people
- **Crossing Times**: Set individual crossing times for each person (1-99 minutes)
- **Generate Solution**: Click to calculate the optimal crossing sequence

### 2. Running the Animation
- **Start**: Begin the animated simulation
- **Pause**: Temporarily pause the animation
- **Stop**: Stop and reset the animation
- **Speed Control**: Adjust animation speed (1=slow, 10=fast)

### 3. Viewing Results
- **Total Time**: Shows the minimum crossing time
- **Current Step**: Displays the current animation step
- **Progress Bar**: Shows animation progress
- **Steps List**: Detailed sequence of all crossing steps

### 4. Examples

#### Example 1: Two People
- Person A: 2 minutes
- Person B: 4 minutes
- **Solution**: Both cross together (4 minutes total)

#### Example 2: Four People (Classic Problem)
- Person A: 1 minute
- Person B: 2 minutes  
- Person C: 5 minutes
- Person D: 10 minutes
- **Optimal Solution**: 17 minutes total
  1. A and B cross (2 min)
  2. A returns (1 min)
  3. C and D cross (10 min)
  4. B returns (2 min)
  5. A and B cross (2 min)

## Troubleshooting

### Build Issues

**Qt6 not found:**
```bash
# Specify Qt6 location explicitly
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt6 ..
```

**Compiler errors:**
- Ensure you have a C++17 compatible compiler
- Check that all required Qt6 modules are installed

**Missing dependencies:**
```bash
# Linux: Install development packages
sudo apt install qt6-base-dev qt6-tools-dev cmake build-essential

# Windows: Install Visual Studio Build Tools or MinGW-w64
```

### Runtime Issues

**Application won't start:**
- Check that Qt6 libraries are in your PATH
- On Windows, Qt6 DLLs might need to be in the same directory as the executable

**GUI appears blank:**
- Update your graphics drivers
- Try running with software rendering: `QT_QUICK_BACKEND=software ./BridgeAndTorchSimulator`

## Development

### Code Organization

- **Person.h/cpp**: Represents individual people with crossing times
- **Bridge.h/cpp**: Manages the bridge state and crossing logic
- **BridgeSolver.h/cpp**: Implements optimal solution algorithms
- **MainWindow.h/cpp**: GUI implementation with Qt6 widgets

### Key Design Decisions

1. **Separation of Concerns**: Logic classes are independent of GUI
2. **Smart Pointers**: Use of `std::shared_ptr` for memory management
3. **Qt Signals/Slots**: For communication between GUI components
4. **Animation System**: Custom animation with interpolation for smooth movement

### Extending the Application

To add new features:

1. **More People**: Modify the max limit in `MainWindow::setupInputControls()`
2. **Sound Effects**: Add Qt Multimedia module and sound resources
3. **Different Algorithms**: Implement in `BridgeSolver` class
4. **Save/Load**: Add file I/O for problem configurations

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/new-feature`)
3. Commit your changes (`git commit -am 'Add new feature'`)
4. Push to the branch (`git push origin feature/new-feature`)
5. Create a Pull Request

## License

This project is created for educational purposes as part of a Data Structures and Algorithms (DAA) project.

## Acknowledgments

- Qt6 framework for the excellent GUI toolkit
- Classic Bridge and Torch problem for the algorithmic challenge
- Modern C++ community for best practices and standards

## Future Enhancements

- 🔄 **Sound Effects**: Audio feedback for crossings and completions
- 🔄 **Save/Load**: Save problem configurations and solutions
- 🔄 **Multiple Themes**: Different visual themes for the interface
- 🔄 **Performance Analytics**: Detailed timing and performance analysis
- 🔄 **Network Mode**: Multi-player collaborative solving
- 🔄 **Mobile Version**: Qt for Mobile adaptation

---

**Version**: 1.0.0  
**Last Updated**: November 2025  
**Author**: DAA Project Team#   B r i d g e - C r o s s i n g - S i m u l a t o r  
 #   B r i d g e - C r o s s i n g - S i m u l a t o r  
 