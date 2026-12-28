/**
 * @file logger.cpp
 * @brief Implementacja systemu logowania aplikacji.
 * 
 * Zawiera custom message handler filtrujący warningi Qt.
 */

#include "logger.h"
#include <QtGlobal>
#include <QString>
#include <cstdio>
#include <cstdlib>

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    if (msg.contains("QSocketNotifier") || 
        msg.contains("Wayland") ||
        type == QtDebugMsg) {
        return;
    }
    
    if (type == QtWarningMsg) {
        fprintf(stderr, "Warning: %s\n", msg.toStdString().c_str());
    } else if (type == QtCriticalMsg) {
        fprintf(stderr, "Critical: %s\n", msg.toStdString().c_str());
    } else if (type == QtFatalMsg) {
        fprintf(stderr, "Fatal: %s\n", msg.toStdString().c_str());
        abort();
    }
}

void initializeLogger()
{
    qInstallMessageHandler(customMessageHandler);
}
