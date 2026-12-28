/**
 * @file thresholdpanel.cpp
 * @brief Implementacja panelu konfiguracji progów alarmowych.
 * 
 * Zawiera interfejs do ustawiania progów dla suszy, przegrzania, suchego powietrza i nocy.
 */

#include "thresholdpanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>

ThresholdPanel::ThresholdPanel(QWidget *parent)
    : QWidget(parent)
{
    buildUi();
}

ThresholdPanel::~ThresholdPanel()
{
  
}

void ThresholdPanel::setLanguage(UiLanguage language)
{
    if (m_language == language)
        return;

    m_language = language;
    retranslateUi();
}

int ThresholdPanel::soilDroughtThreshold()  const { return m_approvedSoilDrought;  }
int ThresholdPanel::tempOverheatThreshold() const { return m_approvedTempOverheat;  }
int ThresholdPanel::airHumidityThreshold()  const { return m_approvedAirHumidity; }
int ThresholdPanel::lightNightThreshold()   const { return m_approvedLightNight; }

QSlider *ThresholdPanel::makeSlider(int min, int max, int value)
{
    QSlider *s = new QSlider(Qt::Horizontal, this);
    s->setRange(min, max);
    s->setValue(value);
    s->setMinimumHeight(28);
    s->setStyleSheet(
        "QSlider::groove:horizontal {"
        "  height: 8px;"
        "  border-radius: 4px;"
        "  background: rgba(255, 255, 255, 0.18);"
        "}"
        "QSlider::sub-page:horizontal {"
        "  background: rgba(125, 211, 252, 0.85);"
        "  border-radius: 4px;"
        "}"
        "QSlider::add-page:horizontal {"
        "  background: rgba(255, 255, 255, 0.10);"
        "  border-radius: 4px;"
        "}"
        "QSlider::handle:horizontal {"
        "  background: #e6f1ff;"
        "  border: 1px solid rgba(15, 23, 42, 0.35);"
        "  width: 18px;"
        "  margin: -6px 0;"
        "  border-radius: 9px;"
        "}"
    );
    return s;
}

void ThresholdPanel::buildUi()
{
    m_box = new QGroupBox(this);
    QFont boxFont = m_box->font();
    boxFont.setPointSize(18);
    boxFont.setBold(true);
    m_box->setFont(boxFont);

    auto *layout = new QVBoxLayout(m_box);
    layout->setSpacing(20);

    QFont controlFont;
    controlFont.setPointSize(16);
    
    QFont labelFont;
    labelFont.setPointSize(48);
    labelFont.setBold(true);

    // Susza 
    m_soilSlider = makeSlider(0, 100, 30);
    m_soilSpin   = new QSpinBox(this);
    m_soilSpin->setRange(0, 100);
    m_soilSpin->setValue(30);
    m_soilSpin->setFont(controlFont);
    m_soilLabel  = new QLabel(this);
    m_soilLabel->setFont(labelFont);
    m_soilLabel->setAlignment(Qt::AlignLeft);
    m_soilLabel->setMaximumHeight(24);
    m_soilLabel->setStyleSheet("QLabel { color: #6ECF90; font-weight: bold; font-size: 16pt; padding: 0px; }");
    connect(m_soilSlider, &QSlider::valueChanged, this, [this](int v){
        m_soilSpin->setValue(v);
        retranslateUi();
    });
    connect(m_soilSpin, qOverload<int>(&QSpinBox::valueChanged), m_soilSlider, &QSlider::setValue);
    {
        auto *section = new QVBoxLayout;
        section->setContentsMargins(0, 0, 0, 0);
        section->setSpacing(10);
        section->addWidget(m_soilLabel);
        auto *row = new QHBoxLayout;
        row->addWidget(m_soilSlider, 1);
        row->addWidget(m_soilSpin);
        section->addLayout(row);
        layout->addLayout(section);
    }

    // Przegrzanie 
    m_tempSlider = makeSlider(0, 50, 35);
    m_tempSpin   = new QSpinBox(this);
    m_tempSpin->setRange(0, 50);
    m_tempSpin->setValue(35);
    m_tempSpin->setFont(controlFont);
    m_tempLabel  = new QLabel(this);
    m_tempLabel->setFont(labelFont);
    m_tempLabel->setAlignment(Qt::AlignLeft);
    m_tempLabel->setMaximumHeight(24);
    m_tempLabel->setStyleSheet("QLabel { color: #D4A31E; font-weight: bold; font-size: 16pt; padding: 0px; }");
    connect(m_tempSlider, &QSlider::valueChanged, this, [this](int v){
        m_tempSpin->setValue(v);
        retranslateUi();
    });
    connect(m_tempSpin, qOverload<int>(&QSpinBox::valueChanged), m_tempSlider, &QSlider::setValue);
    {
        auto *section = new QVBoxLayout;
        section->setContentsMargins(0, 0, 0, 0);
        section->setSpacing(10);
        section->addWidget(m_tempLabel);
        auto *row = new QHBoxLayout;
        row->addWidget(m_tempSlider, 1);
        row->addWidget(m_tempSpin);
        section->addLayout(row);
        layout->addLayout(section);
    }

    // Wilgotność powietrza 
    m_airHumSlider = makeSlider(0, 100, 40);
    m_airHumSpin   = new QSpinBox(this);
    m_airHumSpin->setRange(0, 100);
    m_airHumSpin->setValue(40);
    m_airHumSpin->setFont(controlFont);
    m_airHumLabel  = new QLabel(this);
    m_airHumLabel->setFont(labelFont);
    m_airHumLabel->setAlignment(Qt::AlignLeft);
    m_airHumLabel->setMaximumHeight(24);
    m_airHumLabel->setStyleSheet("QLabel { color: #4FB9E0; font-weight: bold; font-size: 16pt; padding: 0px; }");
    connect(m_airHumSlider, &QSlider::valueChanged, this, [this](int v){
        m_airHumSpin->setValue(v);
        retranslateUi();
    });
    connect(m_airHumSpin, qOverload<int>(&QSpinBox::valueChanged), m_airHumSlider, &QSlider::setValue);
    {
        auto *section = new QVBoxLayout;
        section->setContentsMargins(0, 0, 0, 0);
        section->setSpacing(10);
        section->addWidget(m_airHumLabel);
        auto *row = new QHBoxLayout;
        row->addWidget(m_airHumSlider, 1);
        row->addWidget(m_airHumSpin);
        section->addLayout(row);
        layout->addLayout(section);
    }

    //Oświetlenie 
    m_lightSlider = makeSlider(0, 1000, 200);
    m_lightSpin   = new QSpinBox(this);
    m_lightSpin->setRange(0, 1000);
    m_lightSpin->setValue(200);
    m_lightSpin->setFont(controlFont);
    m_lightLabel  = new QLabel(this);
    m_lightLabel->setFont(labelFont);
    m_lightLabel->setAlignment(Qt::AlignLeft);
    m_lightLabel->setMaximumHeight(24);
    m_lightLabel->setStyleSheet("QLabel { color: #E78BB4; font-weight: bold; font-size: 16pt; padding: 0px; }");
    connect(m_lightSlider, &QSlider::valueChanged, this, [this](int v){
        m_lightSpin->setValue(v);
        retranslateUi();
    });
    connect(m_lightSpin, qOverload<int>(&QSpinBox::valueChanged), m_lightSlider, &QSlider::setValue);
    {
        auto *section = new QVBoxLayout;
        section->setContentsMargins(0, 0, 0, 0);
        section->setSpacing(10);
        section->addWidget(m_lightLabel);
        auto *row = new QHBoxLayout;
        row->addWidget(m_lightSlider, 1);
        row->addWidget(m_lightSpin);
        section->addLayout(row);
        layout->addLayout(section);
    }

    m_applyBtn = new QPushButton(this);
    QFont buttonFont = m_applyBtn->font();
    buttonFont.setPointSize(18);
    buttonFont.setBold(true);
    m_applyBtn->setFont(buttonFont);
    connect(m_applyBtn, &QPushButton::clicked, this, [this](){
        // Zatwierdź bieżące wartości suwaka
        m_approvedSoilDrought = m_soilSlider->value();
        m_approvedTempOverheat = m_tempSlider->value();
        m_approvedAirHumidity = m_airHumSlider->value();
        m_approvedLightNight = m_lightSlider->value();
        emit thresholdsChanged();
    });
    layout->addSpacing(12);
    layout->addWidget(m_applyBtn);

    auto *root = new QVBoxLayout(this);
    root->addWidget(m_box);
    root->setContentsMargins(0, 0, 0, 0);

    retranslateUi();
}

QString ThresholdPanel::text(const QString &pl, const QString &en) const
{
    return (m_language == UiLanguage::English) ? en : pl;
}

void ThresholdPanel::retranslateUi()
{
    if (!m_box)
        return;

    m_box->setTitle(text("Progi alarmowe", "Alarm thresholds"));
    m_soilLabel->setText(text("Próg suszy: %1 %", "Drought threshold: %1 %").arg(m_soilSlider->value()));
    m_tempLabel->setText(text("Próg przegrzania: %1 °C", "Overheat threshold: %1 °C").arg(m_tempSlider->value()));
    m_airHumLabel->setText(text("Próg suchego powietrza: %1 %", "Dry-air threshold: %1 %").arg(m_airHumSlider->value()));
    m_lightLabel->setText(text("Próg nocy: %1 lx", "Night threshold: %1 lx").arg(m_lightSlider->value()));
    m_applyBtn->setText(text("Zatwierdz", "Apply"));
}
