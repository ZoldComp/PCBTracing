#include <QApplication>
#include "ui/mainwindow.h"

/**
 * @brief Application entry point
 * PCB Tracing - Component Matcher
 * 
 * A tool for detecting and matching PCB components based on visual characteristics.
 * Built with C++, Qt6, and OpenCV.
 */
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Set application metadata
    QCoreApplication::setApplicationName("PCB Tracing");
    QCoreApplication::setApplicationVersion("1.0.0");
    QCoreApplication::setOrganizationName("PCBTracing");
    
    // Create and show main window
    MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}
