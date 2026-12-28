/**
 * @file mainwindow.h
 * @brief Główne okno aplikacji cyfrowego bliźniaka rośliny.
 * 
 * Zawiera 3-kolumnowy interfejs: wykresy, stan rośliny, progi i komunikacja.
 */

#pragma once

#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QLineEdit>
#include <QFrame>
#include <QMenu>
#include <QAction>
#include <QGroupBox>
#include <QPoint>
#include <deque>
#include <QtCore/QDateTime>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include "serialmanager.h"
#include "plantavatar.h"
#include "thresholdpanel.h"
#include "sensordata.h"

/**
 * @brief Główne okno aplikacji cyfrowego bliźniaka rośliny.
 *
 * Łączy wszystkie podsystemy:
 * - SerialManager  – komunikacja UART z ESP32,
 * - PlantAvatar    – wizualizacja stanu rośliny,
 * - ThresholdPanel – konfiguracja progów alarmowych.
 *
 * Układ okna (3 kolumny):
 * @verbatim
 * [ Wykresy ] [ Stan rośliny + monitoring ] [ Progi + komunikacja ]
 * @endverbatim
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /** @brief Konstruktor głównego okna aplikacji.
        \param[in] parent -- widget rodzica */
    explicit MainWindow(QWidget *parent = nullptr);
    
    /** @brief Destruktor zamyka połączenie i zwolnia zasoby. */
    ~MainWindow();

private slots:
    /** @brief Slot wywoływany po kliknięciu przycisku "Połącz/Rozłącz". */
    void onConnectClicked();
    
    /** @brief Slot wywoływany gdy otrzymana zostanie pełna ramka danych z sensorów.
        \param[in] data -- ramka danych z czujników */
    void onDataReceived(const SensorData &data);
    
    /** @brief Slot wywoływany gdy zmieni się stan połączenia.
        \param[in] connected -- true jeśli podłączono, false jeśli rozłączono */
    void onConnectionChanged(bool connected);
    
    /** @brief Slot wywoływany gdy występuje błąd komunikacji serialnej.
        \param[in] message -- treść komunikatu błędu */
    void onSerialError(const QString &message);
    
    /** @brief Slot odświeża listę dostępnych portów szeregowych. */
    void refreshPortList();
    
    /** @brief Slot wywoływany gdy użytkownik zmieni język aplikacji. 
        \param[in] index -- indeks wybranego języka */
    void onLanguageChanged(int index);
    
    /** @brief Slot wywoływany po wybraniu "O aplikacji" z menu. */
    void onAboutRequested();

protected:
    /** @brief Filtruje zdarzenia w oknie aplikacji.
        \param[in] watched -- obiekt obserwowany
        \param[in] event -- zdarzenie do przefiltrowania
        \return true jeśli zdarzenie zostało obsłużone, false w przeciwnym razie */
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    /** @brief Buduje główny layout aplikacji. */
    void buildUi();
    
    /** @brief Buduje pasek menu z opcjami Plik/Edycja/Pomoc. */
    void buildMenuBar();
    
    /** @brief Buduje górny pasek tytułu z przyciskami minimalizacji i zamknięcia. */
    QWidget *buildTitleBar();
    
    /** @brief Buduje lewy panel z 4 wykresami. */
    QWidget *buildLeftPanel();
    
    /** @brief Buduje środkowy panel z awatarem rośliny i jej parametrami. */
    QWidget *buildCenterPanel();
    
    /** @brief Buduje prawy panel z progami alarmowymi i komunikacją. */
    QWidget *buildRightPanel();
    
    /** @brief Aplikuje teksty w bieżącym języku do wszystkich elementów UI. */
    void applyLanguage();
    
    /** @brief Zwraca tekst w wybranym języku.
        \param[in] pl -- tekst polski
        \param[in] en -- tekst angielski
        \return tekst w aktualnie wybranym języku */
    QString text(const QString &pl, const QString &en) const;
    
    /** @brief Inicjalizuje 4 niezależne wykresy z osiami czasu i wartości. */
    void initializeCharts();
    
    /** @brief Aktualizuje dane wykresu nową ramką danych z czujników.
        \param[in] data -- nowa ramka danych z czujników */
    void updateCharts(const SensorData &data);
    
    /** @brief Odświeża etykiety nad wykresami z bieżącymi wartościami. */
    void updateChartLabels();

    enum class UiLanguage { Polish, English };

    // Komunikacja 
    SerialManager *m_serial       = nullptr;
    QComboBox     *m_portCombo    = nullptr;
    QComboBox     *m_languageCombo = nullptr;
    QPushButton   *m_connectBtn   = nullptr;
    QLabel        *m_statusDot    = nullptr;
    QWidget       *m_titleBar     = nullptr;
    QLabel        *m_titleLabel   = nullptr;
    QToolButton   *m_menuButton   = nullptr;
    QToolButton   *m_minimizeBtn  = nullptr;
    QToolButton   *m_closeBtn     = nullptr;

    // Centrum 
    PlantAvatar   *m_avatar       = nullptr;
    
    // Labele z nazwami parametrów panelu centralnego 
    QLabel        *m_centerTempNameLabel = nullptr;
    QLabel        *m_centerSoilNameLabel = nullptr;
    QLabel        *m_centerHumidNameLabel = nullptr;
    QLabel        *m_centerLuxNameLabel = nullptr;
    
    QLineEdit     *m_centerTempLabel = nullptr;
    QLineEdit     *m_centerSoilLabel = nullptr;
    QLineEdit     *m_centerHumidLabel = nullptr;
    QLineEdit     *m_centerLuxLabel = nullptr;
    
    QGroupBox     *m_chartsBox    = nullptr;
    
    // Labele z nazwami parametrów 
    QLabel        *m_tempNameLabel = nullptr;
    QLabel        *m_soilNameLabel = nullptr;
    QLabel        *m_humidNameLabel = nullptr;
    QLabel        *m_luxNameLabel = nullptr;
    
    // Labele z aktualnymi wartościami nad wykresami 
    QLineEdit     *m_lblCurrentTemp = nullptr;
    QLineEdit     *m_lblCurrentSoil = nullptr;
    QLineEdit     *m_lblCurrentHumid = nullptr;
    QLineEdit     *m_lblCurrentLux = nullptr;
    
    // 4 niezależne wykresy z własnymi osiami
    QtCharts::QChartView *m_chartViewTemp = nullptr;
    QtCharts::QChartView *m_chartViewSoil = nullptr;
    QtCharts::QChartView *m_chartViewHumid = nullptr;
    QtCharts::QChartView *m_chartViewLux = nullptr;
    
    QtCharts::QChart *m_chartTemp = nullptr;
    QtCharts::QChart *m_chartSoil = nullptr;
    QtCharts::QChart *m_chartHumid = nullptr;
    QtCharts::QChart *m_chartLux = nullptr;
    
    QtCharts::QLineSeries *m_tempSeries = nullptr;
    QtCharts::QLineSeries *m_soilSeries = nullptr;
    QtCharts::QLineSeries *m_humidSeries = nullptr;
    QtCharts::QLineSeries *m_luxSeries = nullptr;
    
    // Osie dla każdego wykresu
    QtCharts::QDateTimeAxis *m_axisXTemp = nullptr;
    QtCharts::QValueAxis *m_axisYTemp = nullptr;
    QtCharts::QDateTimeAxis *m_axisXSoil = nullptr;
    QtCharts::QValueAxis *m_axisYSoil = nullptr;
    QtCharts::QDateTimeAxis *m_axisXHumid = nullptr;
    QtCharts::QValueAxis *m_axisYHumid = nullptr;
    QtCharts::QDateTimeAxis *m_axisXLux = nullptr;
    QtCharts::QValueAxis *m_axisYLux = nullptr;
    
    // Historia danych do wykresu 
    struct DataPoint {
        QDateTime timestamp;
        float temperature;
        float soilMoisture;
        float humidity;
        float lux;
    };
    std::deque<DataPoint> m_dataHistory;
    static const int MAX_DATA_POINTS = 300;
    
    QGroupBox     *m_stateBox     = nullptr;
    QGroupBox     *m_monitoringBox = nullptr;

    // Prawa kolumna 
    ThresholdPanel *m_thresholds  = nullptr;
    QGroupBox      *m_commBox     = nullptr;

    QMenu          *m_fileMenu    = nullptr;
    QMenu          *m_helpMenu    = nullptr;
    QAction        *m_exitAction  = nullptr;
    QAction        *m_aboutAction = nullptr;

    SensorData m_lastData;
    UiLanguage m_language = UiLanguage::Polish;
    bool m_dragging = false;
    QPoint m_dragOffset;
};
