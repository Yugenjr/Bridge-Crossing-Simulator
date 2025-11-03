@echo off
:: Quick test script to verify core logic without Qt dependency

echo Testing Core Logic (without Qt GUI)...
echo.

:: Compile the test program
echo Compiling test program...
g++ -std=c++17 -I./include src/Person.cpp src/Bridge.cpp src/BridgeSolver.cpp test_core_logic.cpp -o test_core_logic.exe

if errorlevel 1 (
    echo ERROR: Compilation failed
    echo Make sure you have a C++17 compatible compiler installed
    echo Try: MinGW-w64, Visual Studio Build Tools, or MSYS2
    pause
    exit /b 1
)

:: Run the test
echo.
echo Running core logic tests...
echo.
test_core_logic.exe

if errorlevel 1 (
    echo.
    echo ERROR: Tests failed
) else (
    echo.
    echo SUCCESS: All core logic tests passed!
    echo You can now proceed to build the full GUI application.
)

echo.
pause