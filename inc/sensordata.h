/**
 * @file sensordata.h
 * @brief Struktura danych z czujników ESP32.
 * 
 * Zawiera wartości wilgotności gleby, temperatury, wilgotności powietrza i natężenia światła.
 */

#pragma once

#include <QMetaType>

/**
 * @brief Struktura przechowująca aktualne odczyty z czujników ESP32.
 *
 * Dane są wypełniane przez SerialManager po sparsowaniu ramki UART,
 * a następnie rozsyłane sygnałem do pozostałych komponentów UI.
 */
struct SensorData {
    float soilMoisture   = 0.0f;  
    float airTemperature = 0.0f;  
    float airHumidity    = 0.0f; 
    float lightLux       = 0.0f;  
    bool  valid          = false; 

    /**
     * @brief Zwraca true jeśli wszystkie wartości mieszczą się w sensownych zakresach.
     * \return true jeśli wszystkie czujniki są w zakresie, false w przeciwnym razie
     */
    bool isInRange() const {
        return soilMoisture   >= 0.0f && soilMoisture   <= 100.0f
            && airTemperature >= 0.0f && airTemperature <= 50.0f
            && airHumidity    >= 0.0f && airHumidity    <= 100.0f
            && lightLux       >= 0.0f && lightLux       <= 1000.0f;
    }
};

Q_DECLARE_METATYPE(SensorData)
