@echo off
:: Build script for Bridge and Torch Simulator on Windows
:: This script automates the build process using CMake

echo ========================================
echo Bridge and Torch Simulator Build Script
echo ========================================
echo.

:: Check if CMake is available
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from https://cmake.org/download/
    pause
    exit /b 1
)

:: Create build directory if it doesn't exist
if not exist build (
    echo Creating build directory...
    mkdir build
)

:: Navigate to build directory
cd build

:: Configure the project
echo Configuring project with CMake...
cmake -DCMAKE_BUILD_TYPE=Release ..
if errorlevel 1 (
    echo ERROR: CMake configuration failed
    echo Make sure Qt6 is installed and accessible
    pause
    exit /b 1
)

:: Build the project
echo.
echo Building project...
cmake --build . --config Release --parallel 4
if errorlevel 1 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

:: Success message
echo.
echo ========================================
echo BUILD SUCCESSFUL!
echo ========================================
echo.
echo The executable is located at:
echo %CD%\Release\BridgeAndTorchSimulator.exe
echo.
echo To run the application:
echo   cd build\Release
echo   BridgeAndTorchSimulator.exe
echo.

:: Ask if user wants to run the application
set /p run="Do you want to run the application now? (y/n): "
if /i "%run%"=="y" (
    echo.
    echo Starting Bridge and Torch Simulator...
    if exist Release\BridgeAndTorchSimulator.exe (
        Release\BridgeAndTorchSimulator.exe
    ) else if exist BridgeAndTorchSimulator.exe (
        BridgeAndTorchSimulator.exe
    ) else (
        echo ERROR: Executable not found
    )
)

pause