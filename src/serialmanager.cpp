/**
 * @file serialmanager.cpp
 * @brief Implementacja zarządzania komunikacją szeregową z ESP32.
 * 
 * Obsługuje otwieranie/zamykanie portu, buforowanie i parsowanie ramek UART.
 */

#include "serialmanager.h"
#include <QSerialPortInfo>
#include <QDir>
#include <QDebug>
#include <QCoreApplication>

SerialManager::SerialManager(QObject *parent)
    : QObject(parent), m_port(nullptr)
{
}

SerialManager::~SerialManager()
{
    m_closing = true;
    disconnectPort();
    
    if (m_port) {
        
        QCoreApplication::processEvents();
        
        m_port->disconnect();  
        if (m_port->isOpen()) {
            m_port->close();
            QCoreApplication::processEvents();  
        }
        delete m_port;
        m_port = nullptr;
    }
}

QStringList SerialManager::availablePorts()
{
#ifdef Q_OS_LINUX
    QStringList names;
    QDir devDir(QStringLiteral("/dev"));
    // Filtrujemy tylko porty USB
    const QStringList patterns = {
        QStringLiteral("ttyUSB*"),
        QStringLiteral("ttyACM*")
    };

    for (const QString &pattern : patterns) {
        const QFileInfoList entries = devDir.entryInfoList(
            QStringList{pattern},
            QDir::System | QDir::Readable | QDir::NoDotAndDotDot,
            QDir::Name);
        for (const QFileInfo &entry : entries)
            names << entry.fileName();
    }

    names.removeDuplicates();
    names.sort(Qt::CaseInsensitive);
    return names;
#else
    QStringList names;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        // Na Windows/Mac również filtrujemy porty USB
        if (info.portName().contains(QStringLiteral("COM"), Qt::CaseInsensitive) ||
            info.description().contains(QStringLiteral("USB"), Qt::CaseInsensitive)) {
            names << info.portName();
        }
    }
    return names;
#endif
}

bool SerialManager::connectPort(const QString &portName)
{
    if (m_port) {
        if (m_port->isOpen())
            m_port->close();
        delete m_port;
        m_port = nullptr;
    }

    m_port = new QSerialPort(this);
    connect(m_port, &QSerialPort::readyRead,
            this,   &SerialManager::onReadyRead);
    connect(m_port, &QSerialPort::errorOccurred,
            this,   &SerialManager::onErrorOccurred);

    m_port->setPortName(portName);
    m_port->setBaudRate(QSerialPort::Baud115200);
    m_port->setDataBits(QSerialPort::Data8);
    m_port->setParity(QSerialPort::NoParity);
    m_port->setStopBits(QSerialPort::OneStop);
    m_port->setFlowControl(QSerialPort::NoFlowControl);

    if (!m_port->open(QIODevice::ReadOnly)) {
        emit errorOccurred(tr("Nie można otworzyć portu: %1").arg(m_port->errorString()));
        return false;
    }

   
    m_port->readAll();
    m_buffer.clear();
    
    emit connectionChanged(true);
    return true;
}

void SerialManager::disconnectPort()
{
    if (m_port) {
        if (m_port->isOpen()) {
            m_port->close();
            QCoreApplication::processEvents(); 
        }
        if (!m_closing) {  
            emit connectionChanged(false);
        }
    }
}

bool SerialManager::isConnected() const
{
    return m_port && m_port->isOpen();
}

void SerialManager::onReadyRead()
{
    if (m_closing || !m_port) return;
    m_buffer += m_port->readAll();

   
    if (m_buffer.size() > 10240) {
        m_buffer.remove(0, m_buffer.size() - 10240);
    }

    while (true) {
        
        int soilIdx = m_buffer.indexOf("SOIL:");
        if (soilIdx < 0) {
            
            if (m_buffer.size() > 100)
                m_buffer.remove(0, m_buffer.size() - 100);
            break;
        }

        
        if (soilIdx > 0)
            m_buffer.remove(0, soilIdx);

       
        int idx = m_buffer.indexOf('\n');
        if (idx < 0) break;

        QString line = QString::fromLatin1(m_buffer.left(idx)).trimmed();
        m_buffer.remove(0, idx + 1);

        if (line.isEmpty()) continue;

        SensorData data;
        if (parseLine(line, data)) {
            emit dataReceived(data);
        } else {
            qWarning() << "SerialManager: niepoprawna ramka:" << line;
        }
    }
}

void SerialManager::onErrorOccurred(QSerialPort::SerialPortError error)
{
    if (m_closing || error == QSerialPort::NoError) return;
    if (!m_port) return;
    emit errorOccurred(m_port->errorString());
    if (m_port->isOpen())
        m_port->close();
    emit connectionChanged(false);
}

bool SerialManager::parseLine(const QString &line, SensorData &out) const
{
    const QString marker = QStringLiteral(";XOR:");
    const int markerIndex = line.lastIndexOf(marker);
    if (markerIndex <= 0)
        return false;

    const QString payload = line.left(markerIndex);
    const QString checksumHex = line.mid(markerIndex + marker.size()).trimmed();

    bool checksumOk = false;
    const uint providedChecksum = checksumHex.toUInt(&checksumOk, 16);
    if (!checksumOk || providedChecksum > 0xFF)
        return false;

    quint8 calculatedChecksum = 0;
    const QByteArray payloadBytes = payload.toLatin1();
    for (char byte : payloadBytes)
        calculatedChecksum ^= static_cast<quint8>(byte);

    if (calculatedChecksum != providedChecksum)
        return false;

    const QStringList tokens = payload.split(';', Qt::SkipEmptyParts);
    if (tokens.size() != 4)
        return false;

    auto extractValue = [](const QString &token, const QString &key, float &val) -> bool {
        if (!token.startsWith(key + ':')) return false;
        bool ok = false;
        val = token.mid(key.length() + 1).toFloat(&ok);
        return ok;
    };

    bool ok = true;
    ok &= extractValue(tokens[0], QStringLiteral("SOIL"), out.soilMoisture);
    ok &= extractValue(tokens[1], QStringLiteral("TEMP"), out.airTemperature);
    ok &= extractValue(tokens[2], QStringLiteral("HUM"),  out.airHumidity);
    ok &= extractValue(tokens[3], QStringLiteral("LUX"),  out.lightLux);

    out.valid = ok && out.isInRange();
    return out.valid;
}
