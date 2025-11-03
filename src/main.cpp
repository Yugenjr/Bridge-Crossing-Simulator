#include <QtWidgets/QApplication>
#include <QtCore/QDir>
#include <QtCore/QStandardPaths>
#include <QtWidgets/QMessageBox>
#include <QtCore/QLoggingCategory>

#include "../include/MainWindow.h"

/**
 * @brief Main function - Entry point of the Bridge and Torch Simulator
 * 
 * This application simulates the classic Bridge and Torch problem where
 * people with different crossing times need to cross a bridge at night
 * using a single torch. The goal is to find the optimal crossing sequence
 * that minimizes the total time.
 * 
 * Features:
 * - Interactive GUI for setting up the problem
 * - Automatic optimal solution calculation
 * - Animated visualization of the crossing sequence
 * - Support for 1-4 people with customizable crossing times
 * 
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @return Exit code (0 for success)
 */
int main(int argc, char *argv[]) {
    // Create the Qt application
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("Bridge and Torch Simulator");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("DAA Project");
    app.setApplicationDisplayName("Bridge and Torch Problem Simulator");
    
    // Enable high DPI scaling for better display on high resolution monitors
    app.setAttribute(Qt::AA_EnableHighDpiScaling);
    app.setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    try {
        // Create and show the main window
        MainWindow window;
        window.show();
        
        // Run the application event loop
        return app.exec();
        
    } catch (const std::exception& e) {
        // Handle any uncaught exceptions
        QMessageBox::critical(nullptr, "Critical Error", 
                            QString("An unexpected error occurred:\n%1").arg(e.what()));
        return 1;
    } catch (...) {
        // Handle any other uncaught exceptions
        QMessageBox::critical(nullptr, "Critical Error", 
                            "An unknown error occurred. The application will exit.");
        return 1;
    }
}