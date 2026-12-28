/**
 * @file thresholdpanel.h
 * @brief Panel konfiguracji progów alarmowych.
 * 
 * Umożliwia użytkownikowi ustawianie progów dla suszy, przegrzania, suchego powietrza i nocy.
 */

#pragma once

#include <QWidget>
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>

/**
 * @brief Panel konfiguracji progów alarmowych.
 *
 * Zawiera suwaki dla:
 * - progu suszy (wilgotność gleby),
 * - progu przegrzania (temperatura),
 * - progu suchego powietrza (wilgotność powietrza),
 * - progu oświetlenia (tryb nocny).
 */
class ThresholdPanel : public QWidget
{
    Q_OBJECT

public:
    enum class UiLanguage { Polish, English };

    /** @brief Konstruktor - tworzy panel z suwakami i spinboxami dla progów.
        \param[in] parent -- widget rodzica (domyślnie nullptr) */
    explicit ThresholdPanel(QWidget *parent = nullptr);
    
    /** @brief Destruktor niszczy elementy UI. */
    ~ThresholdPanel();
    
    /** @brief Zmienia język UI na polski lub angielski.
        \param[in] language -- język UI */
    void setLanguage(UiLanguage language);

    /** @brief Zwraca zatwierdzoną wartość progu suszy . */
    int soilDroughtThreshold()  const;
    
    /** @brief Zwraca zatwierdzoną wartość progu przegrzania . */
    int tempOverheatThreshold() const; 
    
    /** @brief Zwraca zatwierdzoną wartość progu suchego powietrza. */
    int airHumidityThreshold()  const; 
    
    /** @brief Zwraca zatwierdzoną wartość progu nocy - oświetlenie. */
    int lightNightThreshold()   const; 

signals:
    /** @brief Emitowany gdy użytkownik naciśnie przycisk Apply. */
    void thresholdsChanged();

private:
    /** @brief Buduje interfejs z suwakami i spinboxami dla wszystkich progów. */
    void buildUi();
    
    /** @brief Tłumaczy teksty etykiet na aktualnie wybrany język. */
    void retranslateUi();
    
    /** @brief Zwraca tekst w wybranym języku.
        \param[in] pl -- tekst polski
        \param[in] en -- tekst angielski
        \return tekst w aktualnie wybranym języku */
    QString text(const QString &pl, const QString &en) const;
    
    /** @brief Tworzy i konfiguruje suwak z zakresu [min, max].
        \param[in] min -- minimalna wartość suwaka
        \param[in] max -- maksymalna wartość suwaka
        \param[in] value -- początkowa wartość suwaka
        \return wskaźnik na nowotworzony suwak QSlider */
    QSlider *makeSlider(int min, int max, int value);

    UiLanguage m_language = UiLanguage::Polish;
    QGroupBox *m_box = nullptr;

    QSlider *m_soilSlider  = nullptr;
    QSlider *m_tempSlider  = nullptr;
    QSlider *m_airHumSlider = nullptr;
    QSlider *m_lightSlider = nullptr;

    QSpinBox *m_soilSpin    = nullptr;
    QSpinBox *m_tempSpin    = nullptr;
    QSpinBox *m_airHumSpin  = nullptr;
    QSpinBox *m_lightSpin   = nullptr;

    QLabel  *m_soilLabel   = nullptr;
    QLabel  *m_tempLabel   = nullptr;
    QLabel  *m_airHumLabel = nullptr;
    QLabel  *m_lightLabel  = nullptr;

    QPushButton *m_applyBtn = nullptr;

    // Zatwierdzone wartości progów 
    int m_approvedSoilDrought = 30;
    int m_approvedTempOverheat = 35;
    int m_approvedAirHumidity = 40;
    int m_approvedLightNight = 200;
};
