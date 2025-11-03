@echo off
:: Console-based Bridge and Torch Simulator
:: Full functionality without Qt dependency

echo ========================================
echo   🌉 Bridge and Torch Console Simulator
echo ========================================
echo.

:: Compile the console simulator
echo 🔧 Compiling console simulator...
g++ -std=c++17 -I./include src/Person.cpp src/Bridge.cpp src/BridgeSolver.cpp console_simulator.cpp -o BridgeSimulator.exe

if errorlevel 1 (
    echo ❌ ERROR: Compilation failed
    echo Make sure you have a C++17 compatible compiler installed
    pause
    exit /b 1
)

echo ✅ Compilation successful!
echo.
echo 🚀 Starting Bridge and Torch Simulator...
echo    (Full console-based interface with animations)
echo.

:: Run the simulator
BridgeSimulator.exe

echo.
echo 👋 Thanks for using Bridge and Torch Simulator!
pause