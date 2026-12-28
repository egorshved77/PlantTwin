/**
 * @file serialmanager.h
 * @brief Zarządzanie komunikacją szeregową z mikrokontroler em ESP32.
 * 
 * Obsługuje połączenie UART, buforowanie danych i parsowanie ramek protokołu.
 */

#pragma once

#include <QObject>
#include <QSerialPort>
#include <QStringList>
#include "sensordata.h"

/**
 * @brief Zarządza połączeniem z ESP32 przez port szeregowy.
 *
 * Odpowiada za:
 * - skanowanie dostępnych portów COM/ttyUSB,
 * - otwieranie / zamykanie połączenia,
 * - buforowanie i parsowanie ramek danych przychodzących przez UART.
 *
 * Oczekiwany format ramki ASCII (kończony '\\n'):
 * @code
 *   SOIL:<val>;TEMP:<val>;HUM:<val>;LUX:<val>;XOR:<hh>\n
 * @endcode
 * XOR to 8-bitowa suma kontrolna (operacja XOR po bajtach ASCII części
 * "SOIL...;LUX...").
 * Przykład: @c SOIL:45.2;TEMP:22.1;HUM:58.0;LUX:3200;XOR:7A\n
 */
class SerialManager : public QObject
{
    Q_OBJECT

public:
    /** @brief Konstruktor - zarządza komunikacją szeregową.
        \param[in] parent -- parent widget */
    explicit SerialManager(QObject *parent = nullptr);
    
    /** @brief Destruktor zamyka port i zwolnia zasoby. */
    ~SerialManager();

    /** @brief Zwraca listę nazw dostępnych portów szeregowych. */
    static QStringList availablePorts();

    /** @brief Zwraca true jeśli port jest otwarty. */
    bool isConnected() const;

public slots:
    /** @brief Otwiera port szeregowy z baudrate 115200.
        \param[in] portName -- nazwa portu 
        \return true przy sukcesie, false przy błędzie */
    bool connectPort(const QString &portName);

    /** @brief Zamyka aktywne połączenie. */
    void disconnectPort();

signals:
    /** @brief Emitowany po poprawnym sparsowaniu pełnej ramki danych. */
    void dataReceived(const SensorData &data);

    /** @brief Emitowany gdy połączenie zostało nawiązane lub zerwane. */
    void connectionChanged(bool connected);

    /** @brief Emitowany przy błędzie portu szeregowego. */
    void errorOccurred(const QString &message);

private slots:
    /** @brief Slot wywoływany gdy na porcie pojawią się nowe dane do odczytania. */
    void onReadyRead();
    
    /** @brief Slot wywoływany gdy na porcie szeregowym występuje błąd.
        \param[in] error -- typ błędu portu szeregowego */
    void onErrorOccurred(QSerialPort::SerialPortError error);

private:
    /** @brief Parsuje jedną linię ASCII i wypełnia strukturę danych czujników.
        \param[in] line -- linia ASCII do parsowania
        \param[out] out -- struktura danych sensorowych do wypełnienia
        \return true przy sukcesie parsowania, false przy błędzie */
    bool parseLine(const QString &line, SensorData &out) const;

    QSerialPort *m_port = nullptr;
    QByteArray  m_buffer;
    bool m_closing = false;
};
