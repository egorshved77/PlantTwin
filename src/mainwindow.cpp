/**
 * @file mainwindow.cpp
 * @brief Implementacja głównego okna aplikacji.
 * 
 * Zawiera budowę UI, obsługę sygnałów, zarządzanie wykresami i komunikacją.
 */

#include "mainwindow.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMenuBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QFile>
#include <QFont>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>

using namespace QtCharts;

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    return QMainWindow::eventFilter(watched, event);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Cyfrowy Bliźniak Rośliny"));
    setMinimumSize(700, 860);
    resize(1400, 800);

    m_serial = new SerialManager(this);
    connect(m_serial, &SerialManager::dataReceived,
            this,     &MainWindow::onDataReceived);
    connect(m_serial, &SerialManager::connectionChanged,
            this,     &MainWindow::onConnectionChanged);
    connect(m_serial, &SerialManager::errorOccurred,
            this,     &MainWindow::onSerialError);

    buildUi();
    buildMenuBar();
    applyLanguage();

    // Załaduj cyberpunk stylesheet
    QFile styleFile(":/styles/cyberpunk.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QString::fromUtf8(styleFile.readAll());
        qApp->setStyleSheet(style);
        styleFile.close();
    }

    QFont appFont = qApp->font();
    appFont.setPointSize(14);
    qApp->setFont(appFont);

    auto *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::refreshPortList);
    timer->start(3000);
    QTimer::singleShot(0, this, &MainWindow::refreshPortList);
}

MainWindow::~MainWindow()
{
    // Zamknij port przed niszczeniem okna
    if (m_serial) {
        m_serial->disconnectPort();
    }
}

void MainWindow::buildUi()
{
    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto *root = new QHBoxLayout(central);
    root->setSpacing(8);
    root->setContentsMargins(8, 8, 8, 8);

    root->addWidget(buildLeftPanel(),   3);
    root->addWidget(buildCenterPanel(), 4);
    root->addWidget(buildRightPanel(),  3);
}

QWidget *MainWindow::buildLeftPanel()
{
    m_chartsBox = new QGroupBox(this);
    m_chartsBox->setFlat(true);
    auto *chartsLayout = new QVBoxLayout(m_chartsBox);
    chartsLayout->setSpacing(2);
    chartsLayout->setContentsMargins(2, 2, 2, 2);

    // Temperatura
    auto *tempFrame = new QFrame(this);
    tempFrame->setStyleSheet("QFrame { border: 2px solid #D4A31E; background: transparent; padding: 0px; border-radius: 6px; }");
    tempFrame->setMinimumHeight(42);
    auto *tempLayout = new QHBoxLayout(tempFrame);
    m_tempNameLabel = new QLabel(text("Temperatura: ", "Temperature: "));
    m_tempNameLabel->setAlignment(Qt::AlignCenter);
    m_tempNameLabel->setStyleSheet("QLabel { color: #D4A31E; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    m_lblCurrentTemp = new QLineEdit(this);
    m_lblCurrentTemp->setAlignment(Qt::AlignCenter);
    m_lblCurrentTemp->setReadOnly(true);
    m_lblCurrentTemp->setStyleSheet("QLineEdit { font-weight: bold; font-size: 16px; color: #FFDE8C; background: transparent; border: 1px solid #D4A31E; padding: 2px 6px; }");
    m_lblCurrentTemp->setMaximumWidth(50);
    auto *tempUnitLabel = new QLabel("°C");
    tempUnitLabel->setStyleSheet("QLabel { color: #D4A31E; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    tempLayout->addStretch();
    tempLayout->addWidget(m_tempNameLabel, 0);
    tempLayout->addSpacing(4);
    tempLayout->addWidget(m_lblCurrentTemp, 0);
    tempLayout->addSpacing(4);
    tempLayout->addWidget(tempUnitLabel, 0);
    tempLayout->addStretch();
    tempLayout->setContentsMargins(6, 4, 6, 4);
    tempLayout->setSpacing(0);
    
    m_chartViewTemp = new QChartView(this);
    m_chartViewTemp->setRenderHint(QPainter::Antialiasing);
    m_chartViewTemp->setMinimumHeight(140);
    m_chartViewTemp->setFrameShape(QFrame::NoFrame);
    m_chartViewTemp->setStyleSheet("QChartView { background: transparent; border: none; }");
    chartsLayout->addWidget(tempFrame);
    chartsLayout->addWidget(m_chartViewTemp, 1);
    
    // Wilgotność gleby
    auto *soilFrame = new QFrame(this);
    soilFrame->setStyleSheet("QFrame { border: 2px solid #6ECF90; background: transparent; padding: 0px; border-radius: 6px; }");
    soilFrame->setMinimumHeight(42);
    auto *soilLayout = new QHBoxLayout(soilFrame);
    m_soilNameLabel = new QLabel(text("Wilgotność gleby: ", "Soil moisture: "));
    m_soilNameLabel->setAlignment(Qt::AlignCenter);
    m_soilNameLabel->setStyleSheet("QLabel { color: #6ECF90; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    m_lblCurrentSoil = new QLineEdit(this);
    m_lblCurrentSoil->setAlignment(Qt::AlignCenter);
    m_lblCurrentSoil->setReadOnly(true);
    m_lblCurrentSoil->setStyleSheet("QLineEdit { font-weight: bold; font-size: 16px; color: #B8FFD9; background: transparent; border: 1px solid #6ECF90; padding: 2px 6px; }");
    m_lblCurrentSoil->setMaximumWidth(50);
    auto *soilUnitLabel = new QLabel("%");
    soilUnitLabel->setStyleSheet("QLabel { color: #6ECF90; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    soilLayout->addStretch();
    soilLayout->addWidget(m_soilNameLabel, 0);
    soilLayout->addSpacing(4);
    soilLayout->addWidget(m_lblCurrentSoil, 0);
    soilLayout->addSpacing(4);
    soilLayout->addWidget(soilUnitLabel, 0);
    soilLayout->addStretch();
    soilLayout->setContentsMargins(6, 4, 6, 4);
    soilLayout->setSpacing(0);
    
    m_chartViewSoil = new QChartView(this);
    m_chartViewSoil->setRenderHint(QPainter::Antialiasing);
    m_chartViewSoil->setMinimumHeight(140);
    m_chartViewSoil->setFrameShape(QFrame::NoFrame);
    m_chartViewSoil->setStyleSheet("QChartView { background: transparent; border: none; }");
    chartsLayout->addWidget(soilFrame);
    chartsLayout->addWidget(m_chartViewSoil, 1);
    
    // Wilgotność powietrza
    auto *humidFrame = new QFrame(this);
    humidFrame->setStyleSheet("QFrame { border: 2px solid #4FB9E0; background: transparent; padding: 0px; border-radius: 6px; }");
    humidFrame->setMinimumHeight(42);
    auto *humidLayout = new QHBoxLayout(humidFrame);
    m_humidNameLabel = new QLabel(text("Wilgotność powietrza: ", "Air humidity: "));
    m_humidNameLabel->setAlignment(Qt::AlignCenter);
    m_humidNameLabel->setStyleSheet("QLabel { color: #4FB9E0; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    m_lblCurrentHumid = new QLineEdit(this);
    m_lblCurrentHumid->setAlignment(Qt::AlignCenter);
    m_lblCurrentHumid->setReadOnly(true);
    m_lblCurrentHumid->setStyleSheet("QLineEdit { font-weight: bold; font-size: 16px; color: #A8EEFF; background: transparent; border: 1px solid #4FB9E0; padding: 2px 6px; }");
    m_lblCurrentHumid->setMaximumWidth(50);
    auto *humidUnitLabel = new QLabel("%");
    humidUnitLabel->setStyleSheet("QLabel { color: #4FB9E0; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    humidLayout->addStretch();
    humidLayout->addWidget(m_humidNameLabel, 0);
    humidLayout->addSpacing(4);
    humidLayout->addWidget(m_lblCurrentHumid, 0);
    humidLayout->addSpacing(4);
    humidLayout->addWidget(humidUnitLabel, 0);
    humidLayout->addStretch();
    humidLayout->setContentsMargins(6, 4, 6, 4);
    humidLayout->setSpacing(0);
    
    m_chartViewHumid = new QChartView(this);
    m_chartViewHumid->setRenderHint(QPainter::Antialiasing);
    m_chartViewHumid->setMinimumHeight(140);
    m_chartViewHumid->setFrameShape(QFrame::NoFrame);
    m_chartViewHumid->setStyleSheet("QChartView { background: transparent; border: none; }");
    chartsLayout->addWidget(humidFrame);
    chartsLayout->addWidget(m_chartViewHumid, 1);
    
    // Nasłonecznienie
    auto *luxFrame = new QFrame(this);
    luxFrame->setStyleSheet("QFrame { border: 2px solid #E78BB4; background: transparent; padding: 0px; border-radius: 6px; }");
    luxFrame->setMinimumHeight(42);
    auto *luxLayout = new QHBoxLayout(luxFrame);
    m_luxNameLabel = new QLabel(text("Nasłonecznienie: ", "Illuminance: "));
    m_luxNameLabel->setAlignment(Qt::AlignCenter);
    m_luxNameLabel->setStyleSheet("QLabel { color: #E78BB4; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    m_lblCurrentLux = new QLineEdit(this);
    m_lblCurrentLux->setAlignment(Qt::AlignCenter);
    m_lblCurrentLux->setReadOnly(true);
    m_lblCurrentLux->setStyleSheet("QLineEdit { font-weight: bold; font-size: 16px; color: #FFD9ED; background: transparent; border: 1px solid #E78BB4; padding: 2px 6px; }");
    m_lblCurrentLux->setMaximumWidth(50);
    auto *luxUnitLabel = new QLabel("lx");
    luxUnitLabel->setStyleSheet("QLabel { color: #E78BB4; font-size: 16px; font-weight: bold; background: transparent; border: none; }");
    luxLayout->addStretch();
    luxLayout->addWidget(m_luxNameLabel, 0);
    luxLayout->addSpacing(4);
    luxLayout->addWidget(m_lblCurrentLux, 0);
    luxLayout->addSpacing(4);
    luxLayout->addWidget(luxUnitLabel, 0);
    luxLayout->addStretch();
    luxLayout->setContentsMargins(6, 4, 6, 4);
    luxLayout->setSpacing(0);
    
    m_chartViewLux = new QChartView(this);
    m_chartViewLux->setRenderHint(QPainter::Antialiasing);
    m_chartViewLux->setMinimumHeight(140);
    m_chartViewLux->setFrameShape(QFrame::NoFrame);
    m_chartViewLux->setStyleSheet("QChartView { background: transparent; border: none; }");
    chartsLayout->addWidget(luxFrame);
    chartsLayout->addWidget(m_chartViewLux, 1);
    
    initializeCharts();

    return m_chartsBox;
}

QWidget *MainWindow::buildCenterPanel()
{
    m_stateBox = new QGroupBox(this);
    m_stateBox->setFlat(true);
    auto *layout = new QVBoxLayout(m_stateBox);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    m_avatar = new PlantAvatar(this);
    m_avatar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addWidget(m_avatar, 1);
    
    // Parametry poniżej avatara
    auto *paramsLayout = new QVBoxLayout();
    paramsLayout->setSpacing(2);
    paramsLayout->setContentsMargins(6, 8, 6, 4);
    
    // Temperatura
    auto *centerTempFrame = new QFrame(this);
    centerTempFrame->setStyleSheet("QFrame { border: 3px solid #D4A31E; background: transparent; padding: 0px; border-radius: 8px; }");
    centerTempFrame->setMinimumHeight(48);
    auto *centerTempLayout = new QHBoxLayout(centerTempFrame);
    centerTempLayout->setContentsMargins(12, 6, 20, 6);
    centerTempLayout->setSpacing(2);
    
    m_centerTempNameLabel = new QLabel(text("Temperatura: ", "Temperature: "));
    m_centerTempNameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_centerTempNameLabel->setFixedWidth(190);
    m_centerTempNameLabel->setStyleSheet("QLabel { color: #D4A31E; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    
    auto *tempRightLayout = new QHBoxLayout;
    tempRightLayout->setContentsMargins(0, 0, 0, 0);
    tempRightLayout->setSpacing(4);
    m_centerTempLabel = new QLineEdit(this);
    m_centerTempLabel->setAlignment(Qt::AlignCenter);
    m_centerTempLabel->setReadOnly(true);
    m_centerTempLabel->setStyleSheet("QLineEdit { font-weight: bold; font-size: 18px; color: #FFDE8C; background: transparent; border: 2px solid #D4A31E; padding: 4px 8px; }");
    m_centerTempLabel->setMaximumWidth(60);
    auto *centerTempUnitLabel = new QLabel("°C");
    centerTempUnitLabel->setStyleSheet("QLabel { color: #D4A31E; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    tempRightLayout->addWidget(m_centerTempLabel, 0);
    tempRightLayout->addWidget(centerTempUnitLabel, 0);
    
    centerTempLayout->addStretch(1);
    centerTempLayout->addWidget(m_centerTempNameLabel, 0);
    centerTempLayout->addSpacing(2);
    centerTempLayout->addLayout(tempRightLayout);
    centerTempLayout->addStretch(1);
    paramsLayout->addWidget(centerTempFrame);
    
    // Wilgotność gleby
    auto *centerSoilFrame = new QFrame(this);
    centerSoilFrame->setStyleSheet("QFrame { border: 3px solid #6ECF90; background: transparent; padding: 0px; border-radius: 8px; }");
    centerSoilFrame->setMinimumHeight(48);
    auto *centerSoilLayout = new QHBoxLayout(centerSoilFrame);
    centerSoilLayout->setContentsMargins(12, 6, 20, 6);
    centerSoilLayout->setSpacing(2);
    
    m_centerSoilNameLabel = new QLabel(text("Wilgotność gleby: ", "Soil moisture: "));
    m_centerSoilNameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_centerSoilNameLabel->setFixedWidth(190);
    m_centerSoilNameLabel->setStyleSheet("QLabel { color: #6ECF90; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    
    auto *soilRightLayout = new QHBoxLayout;
    soilRightLayout->setContentsMargins(0, 0, 0, 0);
    soilRightLayout->setSpacing(4);
    m_centerSoilLabel = new QLineEdit(this);
    m_centerSoilLabel->setAlignment(Qt::AlignCenter);
    m_centerSoilLabel->setReadOnly(true);
    m_centerSoilLabel->setStyleSheet("QLineEdit { font-weight: bold; font-size: 18px; color: #B8FFD9; background: transparent; border: 2px solid #6ECF90; padding: 4px 8px; }");
    m_centerSoilLabel->setMaximumWidth(60);
    auto *centerSoilUnitLabel = new QLabel("%");
    centerSoilUnitLabel->setStyleSheet("QLabel { color: #6ECF90; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    soilRightLayout->addWidget(m_centerSoilLabel, 0);
    soilRightLayout->addWidget(centerSoilUnitLabel, 0);
    
    centerSoilLayout->addStretch(1);
    centerSoilLayout->addWidget(m_centerSoilNameLabel, 0);
    centerSoilLayout->addSpacing(2);
    centerSoilLayout->addLayout(soilRightLayout);
    centerSoilLayout->addStretch(1);
    paramsLayout->addWidget(centerSoilFrame);
    
    // Wilgotność powietrza
    auto *centerHumidFrame = new QFrame(this);
    centerHumidFrame->setStyleSheet("QFrame { border: 3px solid #4FB9E0; background: transparent; padding: 0px; border-radius: 8px; }");
    centerHumidFrame->setMinimumHeight(48);
    auto *centerHumidLayout = new QHBoxLayout(centerHumidFrame);
    centerHumidLayout->setContentsMargins(12, 6, 20, 6);
    centerHumidLayout->setSpacing(2);
    
    m_centerHumidNameLabel = new QLabel(text("Wilgotność powietrza: ", "Air humidity: "));
    m_centerHumidNameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_centerHumidNameLabel->setFixedWidth(190);
    m_centerHumidNameLabel->setStyleSheet("QLabel { color: #4FB9E0; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    
    auto *humidRightLayout = new QHBoxLayout;
    humidRightLayout->setContentsMargins(0, 0, 0, 0);
    humidRightLayout->setSpacing(4);
    m_centerHumidLabel = new QLineEdit(this);
    m_centerHumidLabel->setAlignment(Qt::AlignCenter);
    m_centerHumidLabel->setReadOnly(true);
    m_centerHumidLabel->setStyleSheet("QLineEdit { font-weight: bold; font-size: 18px; color: #A8EEFF; background: transparent; border: 2px solid #4FB9E0; padding: 4px 8px; }");
    m_centerHumidLabel->setMaximumWidth(60);
    auto *centerHumidUnitLabel = new QLabel("%");
    centerHumidUnitLabel->setStyleSheet("QLabel { color: #4FB9E0; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    humidRightLayout->addWidget(m_centerHumidLabel, 0);
    humidRightLayout->addWidget(centerHumidUnitLabel, 0);
    
    centerHumidLayout->addStretch(1);
    centerHumidLayout->addWidget(m_centerHumidNameLabel, 0);
    centerHumidLayout->addSpacing(2);
    centerHumidLayout->addLayout(humidRightLayout);
    centerHumidLayout->addStretch(1);
    paramsLayout->addWidget(centerHumidFrame);
    
    // Nas\u0142onecznienie
    auto *centerLuxFrame = new QFrame(this);
    centerLuxFrame->setStyleSheet("QFrame { border: 3px solid #E78BB4; background: transparent; padding: 0px; border-radius: 8px; }");
    centerLuxFrame->setMinimumHeight(48);
    auto *centerLuxLayout = new QHBoxLayout(centerLuxFrame);
    centerLuxLayout->setContentsMargins(12, 6, 20, 6);
    centerLuxLayout->setSpacing(2);
    
    m_centerLuxNameLabel = new QLabel(text("Nasłonecznienie: ", "Illuminance: "));
    m_centerLuxNameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_centerLuxNameLabel->setFixedWidth(190);
    m_centerLuxNameLabel->setStyleSheet("QLabel { color: #E78BB4; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    
    auto *luxRightLayout = new QHBoxLayout;
    luxRightLayout->setContentsMargins(0, 0, 0, 0);
    luxRightLayout->setSpacing(4);
    m_centerLuxLabel = new QLineEdit(this);
    m_centerLuxLabel->setAlignment(Qt::AlignCenter);
    m_centerLuxLabel->setReadOnly(true);
    m_centerLuxLabel->setStyleSheet("QLineEdit { font-weight: bold; font-size: 18px; color: #FFD9ED; background: transparent; border: 2px solid #E78BB4; padding: 4px 8px; }");
    m_centerLuxLabel->setMaximumWidth(60);
    auto *centerLuxUnitLabel = new QLabel("lx");
    centerLuxUnitLabel->setStyleSheet("QLabel { color: #E78BB4; font-size: 18px; font-weight: bold; background: transparent; border: none; }");
    luxRightLayout->addWidget(m_centerLuxLabel, 0);
    luxRightLayout->addWidget(centerLuxUnitLabel, 0);
    
    centerLuxLayout->addStretch(1);
    centerLuxLayout->addWidget(m_centerLuxNameLabel, 0);
    centerLuxLayout->addSpacing(2);
    centerLuxLayout->addLayout(luxRightLayout);
    centerLuxLayout->addStretch(1);
    paramsLayout->addWidget(centerLuxFrame);
    
    layout->addLayout(paramsLayout);

    return m_stateBox;
}

QWidget *MainWindow::buildRightPanel()
{
    auto *right   = new QWidget(this);
    auto *rightLy = new QVBoxLayout(right);
    rightLy->setContentsMargins(0, 0, 0, 0);

    // Progi
    m_thresholds = new ThresholdPanel(this);
    connect(m_thresholds, &ThresholdPanel::thresholdsChanged, this, [this]{
        if (m_lastData.valid)
            m_avatar->updateState(m_lastData,
                                  m_thresholds->soilDroughtThreshold(),
                                  m_thresholds->tempOverheatThreshold(),
                                  m_thresholds->airHumidityThreshold(),
                                  m_thresholds->lightNightThreshold());
    });
    rightLy->addWidget(m_thresholds, 7);

    // Panel komunikacji
    auto *commBox    = new QGroupBox(tr("Komunikacja"), this);
    commBox->setFlat(true);
    m_commBox = commBox;
    auto *commLayout = new QVBoxLayout(commBox);

    m_portCombo  = new QComboBox(this);
    m_portCombo->addItem(tr("Wybierz port..."));
    m_connectBtn = new QPushButton(tr("Połącz"), this);
    m_statusDot  = new QLabel("⬤", this);
    m_statusDot->setStyleSheet("color: gray; font-size: 18px;");

    auto *row = new QHBoxLayout;
    row->addWidget(m_portCombo, 1);
    row->addWidget(m_statusDot);

    commLayout->addLayout(row);
    commLayout->addWidget(m_connectBtn);

    connect(m_connectBtn, &QPushButton::clicked,
            this,          &MainWindow::onConnectClicked);

    rightLy->addWidget(commBox, 3);

    return right;
}

void MainWindow::buildMenuBar()
{
    m_fileMenu = menuBar()->addMenu(QString());
    m_exitAction = m_fileMenu->addAction(QString(), this, &QWidget::close);

    m_helpMenu = menuBar()->addMenu(QString());
    m_aboutAction = m_helpMenu->addAction(QString(), this, &MainWindow::onAboutRequested);

    m_languageCombo = new QComboBox(this);
    m_languageCombo->addItem(QStringLiteral("Polski"));
    m_languageCombo->addItem(QStringLiteral("English"));
    m_languageCombo->setCurrentIndex(0);
    connect(m_languageCombo, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &MainWindow::onLanguageChanged);
    menuBar()->setCornerWidget(m_languageCombo, Qt::TopRightCorner);
}

void MainWindow::onConnectClicked()
{
    if (m_serial->isConnected()) {
        m_serial->disconnectPort();
        m_connectBtn->setText(tr("Połącz"));
    } else {
        const QString port = m_portCombo->currentText();
        if (m_portCombo->currentIndex() <= 0 || port.isEmpty()) {
            QMessageBox::warning(this,
                                 tr("Błąd"),
                                 tr("Wybierz port szeregowy."));
            return;
        }
        m_serial->connectPort(port);
        m_connectBtn->setText(tr("Rozłącz"));
    }
}

void MainWindow::onDataReceived(const SensorData &data)
{
    m_lastData = data;

    updateCharts(data);

    m_avatar->updateState(data,
                          m_thresholds->soilDroughtThreshold(),
                          m_thresholds->tempOverheatThreshold(),
                          m_thresholds->airHumidityThreshold(),
                          m_thresholds->lightNightThreshold());

}

void MainWindow::onConnectionChanged(bool connected)
{
    m_statusDot->setStyleSheet(
        connected ? "color: #4caf50; font-size: 18px;"
                  : "color: gray;   font-size: 18px;");
    m_connectBtn->setText(connected ? tr("Rozłącz")
                                    : tr("Połącz"));
    statusBar()->showMessage(
        connected ? tr("Połączono z %1").arg(m_portCombo->currentText())
                  : tr("Rozłączono."));
}

void MainWindow::onSerialError(const QString &message)
{
    statusBar()->showMessage(tr("Błąd: ") + message);
    QMessageBox::critical(this, tr("Błąd portu"), message);
}

void MainWindow::refreshPortList()
{
    const QStringList ports = SerialManager::availablePorts();
    const QString current   = m_portCombo->currentText();
    const bool hadSelectedPort = m_portCombo->currentIndex() > 0;

    m_portCombo->blockSignals(true);
    m_portCombo->clear();
    m_portCombo->addItem(tr("Wybierz port..."));
    m_portCombo->addItems(ports);

    int idx = hadSelectedPort ? m_portCombo->findText(current) : -1;
    if (idx > 0)
        m_portCombo->setCurrentIndex(idx);
    else
        m_portCombo->setCurrentIndex(0);

    m_portCombo->blockSignals(false);
}

void MainWindow::onLanguageChanged(int index)
{
    m_language = (index == 1) ? UiLanguage::English : UiLanguage::Polish;
    applyLanguage();
}

void MainWindow::onAboutRequested()
{
    QMessageBox::about(this,
        text("Cyfrowy Bliźniak Rośliny", "Plant Digital Twin"),
        text("egorshved77",
             "egorshved77"));
}

QString MainWindow::text(const QString &pl, const QString &en) const
{
    return (m_language == UiLanguage::English) ? en : pl;
}

void MainWindow::applyLanguage()
{
    setWindowTitle(text("Cyfrowy Bliźniak Rośliny", "Plant Digital Twin"));

    if (m_chartsBox) {
        m_chartsBox->setTitle(text("Wykresy", "Charts"));
    }
    
    // Aktualizacja nazw parametrów przy zmianie języka
    if (m_tempNameLabel) {
        m_tempNameLabel->setText(text("Temperatura: ", "Temperature: "));
    }
    if (m_soilNameLabel) {
        m_soilNameLabel->setText(text("Wilgotność gleby: ", "Soil moisture: "));
    }
    if (m_humidNameLabel) {
        m_humidNameLabel->setText(text("Wilgotność powietrza: ", "Air humidity: "));
    }
    if (m_luxNameLabel) {
        m_luxNameLabel->setText(text("Nasłonecznienie: ", "Illuminance: "));
    }
    if (m_centerTempNameLabel) {
        m_centerTempNameLabel->setText(text("Temperatura: ", "Temperature: "));
    }
    if (m_centerSoilNameLabel) {
        m_centerSoilNameLabel->setText(text("Wilgotność gleby: ", "Soil moisture: "));
    }
    if (m_centerHumidNameLabel) {
        m_centerHumidNameLabel->setText(text("Wilgotność powietrza: ", "Air humidity: "));
    }
    if (m_centerLuxNameLabel) {
        m_centerLuxNameLabel->setText(text("Nasłonecznienie: ", "Illuminance: "));
    }
    
    // Aktualizacja labelów aktualnych wartości przy zmianie języka
    updateChartLabels();
    
    if (m_stateBox) {
        m_stateBox->setTitle(text("Stan rośliny", "Plant state"));
    }

    if (m_fileMenu) {
        m_fileMenu->setTitle(text("Plik", "File"));
    }
    if (m_helpMenu) {
        m_helpMenu->setTitle(text("Pomoc", "Help"));
    }
    if (m_exitAction) {
        m_exitAction->setText(text("Wyjście", "Exit"));
    }
    if (m_aboutAction) {
        m_aboutAction->setText(text("O programie", "About"));
    }
    if (m_connectBtn) {
        m_connectBtn->setText(m_serial && m_serial->isConnected()
                                  ? text("Rozłącz", "Disconnect")
                                  : text("Połącz", "Connect"));
    }
    if (m_portCombo && m_portCombo->count() > 0) {
        m_portCombo->setItemText(0, text("Wybierz port...", "Select port..."));
    }
    if (m_commBox) {
        m_commBox->setTitle(text("Komunikacja", "Communication"));
    }
    if (m_thresholds) {
        m_thresholds->setLanguage(m_language == UiLanguage::English
                                      ? ThresholdPanel::UiLanguage::English
                                      : ThresholdPanel::UiLanguage::Polish);
    }
    if (m_avatar) {
        m_avatar->setLanguage(m_language == UiLanguage::English
                                  ? PlantAvatar::UiLanguage::English
                                  : PlantAvatar::UiLanguage::Polish);
    }

    statusBar()->showMessage(text("Gotowy – wybierz port i połącz.",
                                  "Ready - select a port and connect."));
}

void MainWindow::initializeCharts()
{
    auto configureChart = [](QChart *chart,
                              QAbstractAxis *axisX,
                              QAbstractAxis *axisY,
                              const QColor &gridColor) {
        chart->setAnimationOptions(QChart::SeriesAnimations);
        chart->legend()->setVisible(false);
        chart->setBackgroundVisible(false);
        chart->setBackgroundBrush(QColor("#0f1728"));
        chart->setPlotAreaBackgroundVisible(true);
        chart->setPlotAreaBackgroundBrush(QColor("#0b1424"));
        chart->setMargins(QMargins(8, 8, 8, 8));

        if (auto *xAxis = qobject_cast<QValueAxis *>(axisX)) {
            xAxis->setLabelsColor(QColor("#e6f1ff"));
            xAxis->setGridLineColor(gridColor);
            xAxis->setLinePenColor(QColor("#7dd3fc"));
            xAxis->setLabelsFont(QFont("Sans Serif", 16));
        }
        if (auto *yAxis = qobject_cast<QValueAxis *>(axisY)) {
            yAxis->setLabelsColor(QColor("#e6f1ff"));
            yAxis->setGridLineColor(gridColor);
            yAxis->setLinePenColor(QColor("#7dd3fc"));
            yAxis->setLabelsFont(QFont("Sans Serif", 16));
        }
        if (auto *xDateAxis = qobject_cast<QDateTimeAxis *>(axisX)) {
            xDateAxis->setLabelsColor(QColor("#e6f1ff"));
            xDateAxis->setGridLineColor(gridColor);
            xDateAxis->setLinePenColor(QColor("#7dd3fc"));
            xDateAxis->setLabelsFont(QFont("Sans Serif", 16));
        }
    };

    m_chartTemp = new QChart();
    
    m_tempSeries = new QLineSeries();
    m_tempSeries->setColor(QColor(255, 87, 34));
    m_tempSeries->setPen(QPen(m_tempSeries->color(), 3.5));
    m_chartTemp->addSeries(m_tempSeries);
    
    m_axisXTemp = new QDateTimeAxis();
    m_axisXTemp->setTickCount(3);
    m_axisXTemp->setFormat("hh:mm");
    m_chartTemp->addAxis(m_axisXTemp, Qt::AlignBottom);
    
    m_axisYTemp = new QValueAxis();
    m_axisYTemp->setRange(0, 50);
    m_chartTemp->addAxis(m_axisYTemp, Qt::AlignLeft);
    
    m_tempSeries->attachAxis(m_axisXTemp);
    m_tempSeries->attachAxis(m_axisYTemp);
    configureChart(m_chartTemp, m_axisXTemp, m_axisYTemp, QColor(91, 212, 255, 64));
    m_chartViewTemp->setChart(m_chartTemp);
    
    m_chartSoil = new QChart();
    
    m_soilSeries = new QLineSeries();
    m_soilSeries->setColor(QColor(139, 69, 19));
    m_soilSeries->setPen(QPen(m_soilSeries->color(), 3.5));
    m_chartSoil->addSeries(m_soilSeries);
    
    m_axisXSoil = new QDateTimeAxis();
    m_axisXSoil->setTickCount(3);
    m_axisXSoil->setFormat("hh:mm");
    m_chartSoil->addAxis(m_axisXSoil, Qt::AlignBottom);
    
    m_axisYSoil = new QValueAxis();
    m_axisYSoil->setRange(0, 100);
    m_chartSoil->addAxis(m_axisYSoil, Qt::AlignLeft);
    
    m_soilSeries->attachAxis(m_axisXSoil);
    m_soilSeries->attachAxis(m_axisYSoil);
    configureChart(m_chartSoil, m_axisXSoil, m_axisYSoil, QColor(249, 168, 212, 55));
    m_chartViewSoil->setChart(m_chartSoil);
    
    m_chartHumid = new QChart();
    
    m_humidSeries = new QLineSeries();
    m_humidSeries->setColor(QColor(33, 150, 243));
    m_humidSeries->setPen(QPen(m_humidSeries->color(), 3.5));
    m_chartHumid->addSeries(m_humidSeries);
    
    m_axisXHumid = new QDateTimeAxis();
    m_axisXHumid->setTickCount(3);
    m_axisXHumid->setFormat("hh:mm");
    m_chartHumid->addAxis(m_axisXHumid, Qt::AlignBottom);
    
    m_axisYHumid = new QValueAxis();
    m_axisYHumid->setRange(0, 100);
    m_chartHumid->addAxis(m_axisYHumid, Qt::AlignLeft);
    
    m_humidSeries->attachAxis(m_axisXHumid);
    m_humidSeries->attachAxis(m_axisYHumid);
    configureChart(m_chartHumid, m_axisXHumid, m_axisYHumid, QColor(125, 211, 252, 55));
    m_chartViewHumid->setChart(m_chartHumid);
    
    m_chartLux = new QChart();
    
    m_luxSeries = new QLineSeries();
    m_luxSeries->setColor(QColor(255, 193, 7));
    m_luxSeries->setPen(QPen(m_luxSeries->color(), 3.5));
    m_chartLux->addSeries(m_luxSeries);
    
    m_axisXLux = new QDateTimeAxis();
    m_axisXLux->setTickCount(3);
    m_axisXLux->setFormat("hh:mm");
    m_chartLux->addAxis(m_axisXLux, Qt::AlignBottom);
    
    m_axisYLux = new QValueAxis();
    m_axisYLux->setRange(0, 1000);
    m_chartLux->addAxis(m_axisYLux, Qt::AlignLeft);
    
    m_luxSeries->attachAxis(m_axisXLux);
    m_luxSeries->attachAxis(m_axisYLux);
    configureChart(m_chartLux, m_axisXLux, m_axisYLux, QColor(249, 168, 212, 55));
    m_chartViewLux->setChart(m_chartLux);
}

void MainWindow::updateCharts(const SensorData &data)
{
    if (!data.valid)
        return;

    DataPoint point;
    point.timestamp = QDateTime::currentDateTime();
    point.temperature = data.airTemperature;
    point.soilMoisture = data.soilMoisture;
    point.humidity = data.airHumidity;
    point.lux = data.lightLux;

    m_dataHistory.push_back(point);

    while (m_dataHistory.size() > MAX_DATA_POINTS) {
        m_dataHistory.pop_front();
    }

    updateChartLabels();

    if (m_dataHistory.empty())
        return;

    qint64 minTime = m_dataHistory.front().timestamp.toMSecsSinceEpoch();
    qint64 maxTime = m_dataHistory.back().timestamp.toMSecsSinceEpoch();
    if (minTime == maxTime)
        maxTime += 60000;

    QDateTime dtMin = QDateTime::fromMSecsSinceEpoch(minTime);
    QDateTime dtMax = QDateTime::fromMSecsSinceEpoch(maxTime);

    m_tempSeries->clear();
    float minTemp = 50, maxTemp = 0;
    for (const auto &point : m_dataHistory) {
        qint64 timeMs = point.timestamp.toMSecsSinceEpoch();
        m_tempSeries->append(timeMs, point.temperature);
        minTemp = qMin(minTemp, point.temperature);
        maxTemp = qMax(maxTemp, point.temperature);
    }
    m_axisXTemp->setRange(dtMin, dtMax);
    m_axisYTemp->setRange(qMax(0.0f, minTemp - 2), maxTemp + 2);


    m_soilSeries->clear();
    float minSoil = 100, maxSoil = 0;
    for (const auto &point : m_dataHistory) {
        qint64 timeMs = point.timestamp.toMSecsSinceEpoch();
        m_soilSeries->append(timeMs, point.soilMoisture);
        minSoil = qMin(minSoil, point.soilMoisture);
        maxSoil = qMax(maxSoil, point.soilMoisture);
    }
    m_axisXSoil->setRange(dtMin, dtMax);
    m_axisYSoil->setRange(qMax(0.0f, minSoil - 5), qMin(100.0f, maxSoil + 5));

    m_humidSeries->clear();
    float minHumid = 100, maxHumid = 0;
    for (const auto &point : m_dataHistory) {
        qint64 timeMs = point.timestamp.toMSecsSinceEpoch();
        m_humidSeries->append(timeMs, point.humidity);
        minHumid = qMin(minHumid, point.humidity);
        maxHumid = qMax(maxHumid, point.humidity);
    }
    m_axisXHumid->setRange(dtMin, dtMax);
    m_axisYHumid->setRange(qMax(0.0f, minHumid - 5), qMin(100.0f, maxHumid + 5));

    m_luxSeries->clear();
    for (const auto &point : m_dataHistory) {
        qint64 timeMs = point.timestamp.toMSecsSinceEpoch();
        m_luxSeries->append(timeMs, point.lux);
    }
    m_axisXLux->setRange(dtMin, dtMax);
    m_axisYLux->setRange(0, 1000);
}

void MainWindow::updateChartLabels()
{
    if (m_lblCurrentTemp) {
        m_lblCurrentTemp->setText(QString::number(m_lastData.airTemperature, 'f', 1));
    }
    if (m_lblCurrentSoil) {
        m_lblCurrentSoil->setText(QString::number(m_lastData.soilMoisture, 'f', 1));
    }
    if (m_lblCurrentHumid) {
        m_lblCurrentHumid->setText(QString::number(m_lastData.airHumidity, 'f', 1));
    }
    if (m_lblCurrentLux) {
        m_lblCurrentLux->setText(QString::number(m_lastData.lightLux, 'f', 0));
    }

    if (m_centerTempLabel) {
        m_centerTempLabel->setText(QString::number(m_lastData.airTemperature, 'f', 1));
    }
    if (m_centerSoilLabel) {
        m_centerSoilLabel->setText(QString::number(m_lastData.soilMoisture, 'f', 1));
    }
    if (m_centerHumidLabel) {
        m_centerHumidLabel->setText(QString::number(m_lastData.airHumidity, 'f', 1));
    }
    if (m_centerLuxLabel) {
        m_centerLuxLabel->setText(QString::number(m_lastData.lightLux, 'f', 0));
    }
}
