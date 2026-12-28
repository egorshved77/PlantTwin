/**
 * @file main.cpp
 * @brief Punkt wejścia aplikacji PlantTwin.
 * 
 * Inicjalizuje Qt, konfiguruje logger i wyświetla główne okno.
 */

#include <QApplication>
#include <QSerialPort>
#include "mainwindow.h"
#include "sensordata.h"
#include "logger.h"

/**
 * @brief Punkt wejścia aplikacji.
 *
 * Inicjalizuje QApplication i wyświetla główne okno.
 */
int main(int argc, char *argv[])
{   
    initializeLogger();
    
    QApplication app(argc, argv);
    qRegisterMetaType<SensorData>("SensorData");
    qRegisterMetaType<QSerialPort::SerialPortError>("QSerialPort::SerialPortError");
    app.setApplicationName(QCoreApplication::translate("main", "PlantTwin"));
    
    app.setStyle("Fusion");

    MainWindow window;
    window.show();

    return app.exec();
}
