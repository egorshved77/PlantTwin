/**
 * @file plant_twin_esp32.ino
 * @brief Firmware cyfrowego bliźniaka rośliny – KM1.
 *
 * Czujniki:
 *  - Wilgotność gleby : analogowy (pin 15), surowy ADC 0–4095 → 0–100 %
 *  - DHT11            : temperatura i wilgotność powietrza (pin 4)
 *  - Fotorezystor (LDR): natężenie oświetlenia (analog pin 2)
 *
 * Format ramki UART (115200 baud, '\n' jako terminator):
 *   SOIL:<val>;TEMP:<val>;HUM:<val>;LUX:<val>;XOR:<hh>\n
 * Przykład:
 *   SOIL:45.20;TEMP:22.10;HUM:58.00;LUX:3200.00;XOR:7A
 *
 * @note Zainstaluj bibliotekę DHT sensor library (Adafruit) przez Arduino IDE.
 */

#include <Arduino.h>
#include <DHT.h>


constexpr int PIN_SOIL  = 15;   ///< Analogowy czujnik wilgotności gleby (pin 15)
constexpr int PIN_DHT   = 4;    ///< DHT11 – temperatura i wilgotność powietrza (pin 4)
constexpr int PIN_LIGHT = 2;   ///< Fotorezystor (LDR) w dzielniku napięcia (pin 2)


constexpr unsigned long SEND_INTERVAL_MS = 2000; ///< DHT11 zaleca odczyt nie częściej niż ~1 Hz
constexpr int BAUD_RATE = 115200;


DHT dht(PIN_DHT, DHT11);


/**
 * @brief Mapuje surowy odczyt ADC (0–4095) czujnika gleby na procent suchości (100 = suchy, 0 = mokry).

 * Zakres należy skalibrować dla konkretnego czujnika:
 *   RAW_DRY  = odczyt gdy czujnik jest suchy (powietrze)
 *   RAW_WET  = odczyt gdy czujnik jest zanurzony w wodzie
 */
float soilRawToPercent(int raw)
{
    constexpr int RAW_DRY = 3200;
    constexpr int RAW_WET =  800;
    float pct = 100.0f * (raw - RAW_WET) / float(RAW_DRY - RAW_WET);
    return constrain(pct, 0.0f, 100.0f);
}

/**
 * @brief Mapuje surowy odczyt ADC (0–4095) z fotorezystora na przybliżone luksy.
 *
 * Dla LDR to przybliżenie. Skalibruj RAW_DARK i RAW_BRIGHT na podstawie
 * realnych pomiarów. Jeśli wartości idą "odwrotnie", zamień je miejscami.
 */
float lightRawToLux(int raw)
{
    constexpr int RAW_DARK   = 3500;
    constexpr int RAW_BRIGHT = 500;

    float lightPct = 100.0f * (RAW_DARK - raw) / float(RAW_DARK - RAW_BRIGHT);
    lightPct = constrain(lightPct, 0.0f, 100.0f);

    // Umowna skala 0-1000 lx dla prostego LDR (przybliżenie).
    return lightPct * 10.0f;
}

void setup()
{
    Serial.begin(BAUD_RATE);
    dht.begin();
    analogReadResolution(12); 
    delay(2000);              
}

void loop()
{
    static unsigned long lastSend = 0;
    unsigned long now = millis();

    if (now - lastSend >= SEND_INTERVAL_MS) {
        lastSend = now;

        float soilPct  = soilRawToPercent(analogRead(PIN_SOIL));
        float tempC    = dht.readTemperature();
        float airHum   = dht.readHumidity();
        float lux      = lightRawToLux(analogRead(PIN_LIGHT));

        // Sprawdzenie poprawności odczytu DHT
        if (isnan(tempC) || isnan(airHum)) {
            Serial.println("ERROR:DHT_READ_FAILED");
            return;
        }
        char payload[96];
        snprintf(payload, sizeof(payload),
                 "SOIL:%.2f;TEMP:%.2f;HUM:%.2f;LUX:%.2f",
                 soilPct, tempC, airHum, lux);

        uint8_t checksum = 0;
        for (size_t i = 0; payload[i] != '\0'; ++i)
            checksum ^= static_cast<uint8_t>(payload[i]);

        Serial.printf("%s;XOR:%02X\n", payload, checksum);
    }
}