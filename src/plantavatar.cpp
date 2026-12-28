/**
 * @file plantavatar.cpp
 * @brief Implementacja wizualizacji graficznej stanu rośliny.
 * 
 * Zawiera rysowanie rośliny, animacje oraz zmianę wyglądu w zależności od stanu czujników.
 */

#include "plantavatar.h"

#include <QVBoxLayout>
#include <QFont>
#include <QPainterPath>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <QFrame>
#include <QResizeEvent>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;


QPainterPath makeLeafPath(qreal size = 1.0)
{
    QPainterPath p;
    p.moveTo(0, 0);
    p.cubicTo( 24 * size, -10 * size,  28 * size, -40 * size,  0, -60 * size);
    p.cubicTo(-28 * size, -40 * size, -24 * size, -10 * size,  0,   0);
    return p;
}

// Żyłka główna
QPainterPath makeLeafMidrib(qreal size = 1.0)
{
    QPainterPath p;
    p.moveTo(0, 0);
    p.lineTo(0, -56 * size);
    return p;
}

// Jedna żyłka boczna 
QPainterPath makeLeafVein(int idx, qreal size = 1.0)
{
    qreal vy = -12.0 * idx * size;
    qreal ex = (16.0 + idx * 2.0) * size;
    qreal ey = (vy - 14.0 * size);
    QPainterPath p;
    p.moveTo(0, vy);
    p.quadTo(ex, vy - 6 * size, ex, ey);
    return p;
}

// Trapezoidalna doniczka 
QPolygonF makePotBody()
{
    QPolygonF poly;
    poly << QPointF(-38,  0)
         << QPointF( 38,  0)
         << QPointF( 28, 56)
         << QPointF(-28, 56);
    return poly;
}

// Podświetlenie lewy pasek połysku na doniczce
QPolygonF makePotShine()
{
    QPolygonF poly;
    poly << QPointF(-30,  6)
         << QPointF(-14,  6)
         << QPointF(-20, 40)
         << QPointF(-34, 40);
    return poly;
}


QPainterPath makeCrack1()
{
    QPainterPath p;
    p.moveTo( 8, 10);
    p.lineTo(18, 28);
    p.lineTo(12, 42);
    return p;
}
QPainterPath makeCrack2()
{
    QPainterPath p;
    p.moveTo(-12, 14);
    p.lineTo( -6, 30);
    return p;
}


QPainterPath makeHeatWave(qreal xOff, qreal side)
{
    QPainterPath p;
    p.moveTo(xOff, -118);
    p.cubicTo(xOff + side * 6, -130,
              xOff - side * 6, -148,
              xOff + side * 4, -160);
    return p;
}
QPainterPath makeHeatWave2(qreal xOff, qreal side)
{
    QPainterPath p;
    p.moveTo(xOff + side * 5, -122);
    p.cubicTo(xOff + side * 10, -136,
              xOff,             -152,
              xOff + side * 8,  -164);
    return p;
}


QPainterPath makeSmilePath()
{
    QPainterPath path;
   
    path.moveTo(-8, -98);
    path.cubicTo(-4, -92, 4, -92, 8, -98);
    return path;
}
QPainterPath makeFrownPath()
{
    QPainterPath path;
    path.moveTo(-8, -94);
    path.cubicTo(-4, -100, 4, -100, 8, -94);
    return path;
}
QPainterPath makeNeutralPath()
{
    QPainterPath path;
    path.moveTo(-7, -96);
    path.lineTo( 7, -96);
    return path;
}


QPainterPath makeStemPath()
{
    QPainterPath p;
    p.moveTo(0, -6);
    p.cubicTo(-10, -40,  10, -80, 0, -120);
    return p;
}

QPainterPath makeStemHighlight()
{
    QPainterPath p;
    p.moveTo(-1, -6);
    p.cubicTo(-6, -38, 5, -78, -1, -118);
    return p;
}

QPainterPath makeMoonCrescent()
{
  
    QPainterPath p;
    p.addEllipse(QPointF(0, 0), 18, 18);
    return p;
}

} 


PlantAvatar::PlantAvatar(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    m_graphicsView = new QGraphicsView(this);
    m_graphicsView->setFrameShape(QFrame::NoFrame);
    m_graphicsView->setRenderHint(QPainter::Antialiasing);
    m_graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_graphicsView->setAlignment(Qt::AlignCenter);
    m_graphicsView->setMinimumSize(0, 0);
    m_graphicsView->setStyleSheet("QGraphicsView { border: none; background: transparent; }");

    buildPlantScene();

    m_statusLabel = new QLabel(this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("QLabel { font-size: 36px; font-weight: bold; }");
    QFont statusFont = m_statusLabel->font();
    statusFont.setPixelSize(36);
    statusFont.setBold(true);
    m_statusLabel->setFont(statusFont);

    layout->addWidget(m_graphicsView, 1);
    layout->addWidget(m_statusLabel);

    fitSceneToView();
    applyOptimal();
}

PlantAvatar::~PlantAvatar()
{
    stopAnimation();
}

void PlantAvatar::buildPlantScene()
{
    m_scene = new QGraphicsScene(this);
  
    m_scene->setSceneRect(-115, -180, 230, 300);
    m_scene->setBackgroundBrush(Qt::transparent);
    m_graphicsView->setScene(m_scene);

  
    m_moonItem = m_scene->addEllipse(148, -155, 36, 36);
    m_moonItem->setPen(Qt::NoPen);
    m_moonItem->setBrush(QColor(232, 239, 248, 220));
    m_moonItem->setVisible(false);
    m_moonItem->setZValue(-9);

  
    m_moonMask = m_scene->addEllipse(157, -150, 30, 30);
    m_moonMask->setPen(Qt::NoPen);
    m_moonMask->setBrush(QColor(26, 26, 46));   
    m_moonMask->setVisible(false);
    m_moonMask->setZValue(-8);

    m_starLeft  = m_scene->addEllipse(-76, -128, 4, 4);
    m_starLeft->setPen(Qt::NoPen);
    m_starLeft->setBrush(QColor(255, 255, 255, 160));
    m_starLeft->setVisible(false);
    m_starLeft->setZValue(-9);

    m_starRight = m_scene->addEllipse(82, -100, 5, 5);
    m_starRight->setPen(Qt::NoPen);
    m_starRight->setBrush(QColor(255, 255, 255, 140));
    m_starRight->setVisible(false);
    m_starRight->setZValue(-9);


    m_starExtra1 = m_scene->addEllipse(-55, -160, 3, 3);
    m_starExtra1->setPen(Qt::NoPen);
    m_starExtra1->setBrush(QColor(255, 255, 255, 130));
    m_starExtra1->setVisible(false);
    m_starExtra1->setZValue(-9);

    m_starExtra2 = m_scene->addEllipse(95, -148, 4, 4);
    m_starExtra2->setPen(Qt::NoPen);
    m_starExtra2->setBrush(QColor(255, 255, 255, 110));
    m_starExtra2->setVisible(false);
    m_starExtra2->setZValue(-9);

   
    m_plantGroup = new QGraphicsItemGroup();
    m_plantGroup->setTransformOriginPoint(0, 50);
    m_scene->addItem(m_plantGroup);

   
    m_potShadowItem = new QGraphicsEllipseItem(-48, 90, 96, 18);
    m_potShadowItem->setPen(Qt::NoPen);
    m_potShadowItem->setBrush(QColor(0, 0, 0, 40));
    m_potShadowItem->setZValue(0);
    m_plantGroup->addToGroup(m_potShadowItem);


    m_potBody = new QGraphicsPolygonItem(makePotBody());
    m_potBody->setPen(Qt::NoPen);
    m_potBody->setBrush(QColor("#7B4E2A"));
    m_potBody->setZValue(1);
    m_plantGroup->addToGroup(m_potBody);

  
    m_potShine = new QGraphicsPolygonItem(makePotShine());
    m_potShine->setPen(Qt::NoPen);
    m_potShine->setBrush(QColor(255, 255, 255, 28));
    m_potShine->setZValue(2);
    m_plantGroup->addToGroup(m_potShine);

   
    m_potRim = new QGraphicsEllipseItem(-42, -8, 84, 18);
    m_potRim->setPen(Qt::NoPen);
    m_potRim->setBrush(QColor("#8D6E63"));
    m_potRim->setZValue(2);
    m_plantGroup->addToGroup(m_potRim);

  
    m_soilItem = new QGraphicsEllipseItem(-34, -4, 68, 12);
    m_soilItem->setPen(Qt::NoPen);
    m_soilItem->setBrush(QColor("#4E342E"));
    m_soilItem->setZValue(3);
    m_plantGroup->addToGroup(m_soilItem);

   
    m_crackItem1 = new QGraphicsPathItem(makeCrack1());
    m_crackItem1->setPen(QPen(QColor(90, 50, 20, 130), 1.2, Qt::SolidLine, Qt::RoundCap));
    m_crackItem1->setBrush(Qt::NoBrush);
    m_crackItem1->setVisible(false);
    m_crackItem1->setZValue(2);
    m_plantGroup->addToGroup(m_crackItem1);

    m_crackItem2 = new QGraphicsPathItem(makeCrack2());
    m_crackItem2->setPen(QPen(QColor(90, 50, 20, 130), 1.2, Qt::SolidLine, Qt::RoundCap));
    m_crackItem2->setBrush(Qt::NoBrush);
    m_crackItem2->setVisible(false);
    m_crackItem2->setZValue(2);
    m_plantGroup->addToGroup(m_crackItem2);


    m_stemItem = new QGraphicsPathItem(makeStemPath());
    m_stemItem->setPen(QPen(QColor("#2E7D32"), 8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    m_stemItem->setBrush(Qt::NoBrush);
    m_stemItem->setZValue(4);
    m_plantGroup->addToGroup(m_stemItem);

   
    m_stemHighlight = new QGraphicsPathItem(makeStemHighlight());
    m_stemHighlight->setPen(QPen(QColor(255, 255, 255, 45), 3, Qt::SolidLine, Qt::RoundCap));
    m_stemHighlight->setBrush(Qt::NoBrush);
    m_stemHighlight->setZValue(4);
    m_plantGroup->addToGroup(m_stemHighlight);

   
    auto addLeaf = [&](QGraphicsPathItem *&item,
                       QGraphicsPathItem *&midrib,
                       qreal px, qreal py, qreal rot,
                       const QColor &color, qreal size) {
        item = new QGraphicsPathItem(makeLeafPath(size));
        item->setPos(px, py);
        item->setRotation(rot);
        item->setPen(Qt::NoPen);
        item->setBrush(color);
        item->setZValue(5);
        m_plantGroup->addToGroup(item);

        midrib = new QGraphicsPathItem(makeLeafMidrib(size));
        midrib->setPos(px, py);
        midrib->setRotation(rot);
        midrib->setPen(QPen(QColor(0, 0, 0, 28), 1.5, Qt::SolidLine, Qt::RoundCap));
        midrib->setBrush(Qt::NoBrush);
        midrib->setZValue(5);
        m_plantGroup->addToGroup(midrib);
    };

    addLeaf(m_leafLeft,    m_leafLeftMidrib,    -6,  -30, -40, QColor("#4CAF50"), 0.82);
    addLeaf(m_leafRight,   m_leafRightMidrib,    8,  -45,  35, QColor("#43A047"), 0.78);
    addLeaf(m_leafMidLeft, m_leafMidLeftMidrib, -14, -58, -52, QColor("#4CAF50"), 0.68);
    addLeaf(m_leafMidRight,m_leafMidRightMidrib, 12, -62,  44, QColor("#43A047"), 0.65);
    addLeaf(m_leafTop,     m_leafTopMidrib,       0, -90,   0, QColor("#66BB6A"), 0.72);

   
    for (int i = 1; i <= 4; ++i) {
       
        auto *vR = new QGraphicsPathItem(makeLeafVein(i, 0.82));
        vR->setPos(-6, -30);
        vR->setRotation(-40);
        vR->setPen(QPen(QColor(0, 0, 0, 18), 1.0, Qt::SolidLine, Qt::RoundCap));
        vR->setBrush(Qt::NoBrush);
        vR->setZValue(5);
        m_plantGroup->addToGroup(vR);
        m_leafVeinsLeft.append(vR);

       
        auto *vL = new QGraphicsPathItem();
        QPainterPath vp = makeLeafVein(i, 0.82);
        QTransform flip;
        flip.scale(-1, 1);
        vL->setPath(flip.map(vp));
        vL->setPos(-6, -30);
        vL->setRotation(-40);
        vL->setPen(QPen(QColor(0, 0, 0, 18), 1.0, Qt::SolidLine, Qt::RoundCap));
        vL->setBrush(Qt::NoBrush);
        vL->setZValue(5);
        m_plantGroup->addToGroup(vL);
        m_leafVeinsLeft.append(vL);
    }

  
    for (int i = 0; i < 5; ++i) {
        qreal angle = -90.0 + i * 72.0;
        qreal rad   = angle * kPi / 180.0;
        qreal px    = std::cos(rad) * 24.0;
        qreal py    = std::sin(rad) * 24.0 - 150.0;

        QPainterPath petalPath;
        petalPath.addEllipse(QPointF(0, -16), 7, 16);

        m_flowerPetal[i] = new QGraphicsPathItem(petalPath);
        m_flowerPetal[i]->setPos(px, py);
        m_flowerPetal[i]->setRotation(angle - 90.0);
        m_flowerPetal[i]->setPen(Qt::NoPen);
        m_flowerPetal[i]->setBrush(QColor("#F48FB1"));
        m_flowerPetal[i]->setZValue(6);
        m_plantGroup->addToGroup(m_flowerPetal[i]);
    }

    m_eyeLeft  = new QGraphicsEllipseItem(-10, -115, 6, 9);
    m_eyeLeft->setPen(Qt::NoPen);
    m_eyeLeft->setBrush(QColor("#1B1F2A"));
    m_eyeLeft->setZValue(7);
    m_plantGroup->addToGroup(m_eyeLeft);

    m_eyeRight = new QGraphicsEllipseItem( 4, -115, 6, 9);
    m_eyeRight->setPen(Qt::NoPen);
    m_eyeRight->setBrush(QColor("#1B1F2A"));
    m_eyeRight->setZValue(7);
    m_plantGroup->addToGroup(m_eyeRight);

   
    m_eyeShineLeft = new QGraphicsEllipseItem(-8, -114, 2.5, 2.5);
    m_eyeShineLeft->setPen(Qt::NoPen);
    m_eyeShineLeft->setBrush(QColor(255, 255, 255, 175));
    m_eyeShineLeft->setZValue(8);
    m_plantGroup->addToGroup(m_eyeShineLeft);

    m_eyeShineRight = new QGraphicsEllipseItem(6, -114, 2.5, 2.5);
    m_eyeShineRight->setPen(Qt::NoPen);
    m_eyeShineRight->setBrush(QColor(255, 255, 255, 175));
    m_eyeShineRight->setZValue(8);
    m_plantGroup->addToGroup(m_eyeShineRight);


    m_blushLeft = new QGraphicsEllipseItem(-18, -108, 10, 6);
    m_blushLeft->setPen(Qt::NoPen);
    m_blushLeft->setBrush(QColor(255, 105, 135, 65));
    m_blushLeft->setZValue(7);
    m_blushLeft->setVisible(false);
    m_plantGroup->addToGroup(m_blushLeft);

    m_blushRight = new QGraphicsEllipseItem(8, -108, 10, 6);
    m_blushRight->setPen(Qt::NoPen);
    m_blushRight->setBrush(QColor(255, 105, 135, 65));
    m_blushRight->setZValue(7);
    m_blushRight->setVisible(false);
    m_plantGroup->addToGroup(m_blushRight);

    m_mouthItem = new QGraphicsPathItem(makeSmilePath());
    m_mouthItem->setPen(QPen(QColor("#1B1F2A"), 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    m_mouthItem->setBrush(Qt::NoBrush);
    m_mouthItem->setZValue(7);
    m_plantGroup->addToGroup(m_mouthItem);

   
    m_heatWaveLeft   = new QGraphicsPathItem(makeHeatWave(-20, -1));
    m_heatWaveLeft2  = new QGraphicsPathItem(makeHeatWave2(-25, -1));
    m_heatWaveRight  = new QGraphicsPathItem(makeHeatWave( 20,  1));
    m_heatWaveRight2 = new QGraphicsPathItem(makeHeatWave2( 15,  1));

    for (auto *hw : {m_heatWaveLeft, m_heatWaveLeft2, m_heatWaveRight, m_heatWaveRight2}) {
        hw->setPen(QPen(QColor("#FF7043"), 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        hw->setBrush(Qt::NoBrush);
        hw->setVisible(false);
        hw->setZValue(8);
        m_plantGroup->addToGroup(hw);
    }


   
    for (int d = 0; d < 3; ++d) {
        QPainterPath dropPath;
        dropPath.moveTo(0,  0);
        dropPath.cubicTo(-5,  8, -5, 16,  0, 18);
        dropPath.cubicTo( 5, 16,  5,  8,  0,  0);

        m_waterDrop[d] = new QGraphicsPathItem(dropPath);
        m_waterDrop[d]->setPos((d - 1) * 22.0, -80);
        m_waterDrop[d]->setPen(Qt::NoPen);
        m_waterDrop[d]->setBrush(QColor("#7DD3FC"));
        m_waterDrop[d]->setVisible(false);
        m_waterDrop[d]->setZValue(8);
        m_plantGroup->addToGroup(m_waterDrop[d]);
    }

    fitSceneToView();
}


void PlantAvatar::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    fitSceneToView();
}

void PlantAvatar::fitSceneToView()
{
    if (!m_graphicsView || !m_scene)
        return;
    m_graphicsView->fitInView(
        m_scene->itemsBoundingRect().adjusted(-18, -18, 18, 18),
        Qt::KeepAspectRatio);
}

void PlantAvatar::setLanguage(UiLanguage language)
{
    if (m_language == language) return;
    m_language = language;
    applyCurrentState();
}

void PlantAvatar::updateState(const SensorData &data,
                              int droughtThreshold,
                              int overheatThreshold,
                              int airHumidityThreshold,
                              int nightThreshold)
{
    if (data.soilMoisture < droughtThreshold) {
        m_state = State::Drought;  applyDrought();
    } else if (data.airTemperature > overheatThreshold) {
        m_state = State::Overheat; applyOverheat();
    } else if (data.airHumidity < airHumidityThreshold) {
        m_state = State::DryAir;   applyDryAir();
    } else if (data.lightLux < nightThreshold) {
        m_state = State::Night;    applyNight();
    } else {
        m_state = State::Optimal;  applyOptimal();
    }
}

QString PlantAvatar::text(const QString &pl, const QString &en) const
{
    return (m_language == UiLanguage::English) ? en : pl;
}

void PlantAvatar::applyCurrentState()
{
    switch (m_state) {
    case State::Optimal:  applyOptimal();  break;
    case State::Drought:  applyDrought();  break;
    case State::DryAir:   applyDryAir();   break;
    case State::Overheat: applyOverheat(); break;
    case State::Night:    applyNight();    break;
    }
}


void PlantAvatar::configureFace(bool happy, bool tired, bool asleep, bool angry)
{
    if (!m_eyeLeft || !m_eyeRight || !m_mouthItem) return;

   
    const bool showShine = !asleep;
    if (m_eyeShineLeft)  m_eyeShineLeft->setVisible(showShine);
    if (m_eyeShineRight) m_eyeShineRight->setVisible(showShine);

  
    if (m_blushLeft)  m_blushLeft->setVisible(happy);
    if (m_blushRight) m_blushRight->setVisible(happy);

    if (asleep) {
        m_eyeLeft->setRect(-10, -112, 7, 2.0);
        m_eyeRight->setRect(  3, -112, 7, 2.0);
        m_mouthItem->setPath(makeNeutralPath());
    } else if (angry) {
        m_eyeLeft->setRect(-10, -115, 6, 9);
        m_eyeRight->setRect(  4, -115, 6, 9);
        m_mouthItem->setPath(makeFrownPath());
    } else if (tired) {
        m_eyeLeft->setRect(-10, -112, 7, 3.5);
        m_eyeRight->setRect(  3, -112, 7, 3.5);
        m_mouthItem->setPath(makeNeutralPath());
    } else if (happy) {
        m_eyeLeft->setRect(-10, -115, 6, 9);
        m_eyeRight->setRect(  4, -115, 6, 9);
        m_mouthItem->setPath(makeSmilePath());
    } else {
        m_eyeLeft->setRect(-10, -115, 6, 9);
        m_eyeRight->setRect(  4, -115, 6, 9);
        m_mouthItem->setPath(makeNeutralPath());
    }
}


void PlantAvatar::applyPalette(const QColor &stemColor,
                               const QColor &leafColor,
                               const QColor &potColor,
                               const QColor & ,
                               const QColor &accentColor,
                               const QString &statusText,
                               const QColor &statusColor,
                               qreal leftLeafAngle,
                               qreal rightLeafAngle,
                               qreal topLeafAngle,
                               bool showHeatWaves,
                               bool showMoon,
                               bool showCracks,
                               bool showDrops,
                               bool showFlower)
{
    // Łodyga
    if (m_stemItem)
        m_stemItem->setPen(QPen(stemColor, 8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));

    // Liście
    auto setLeaf = [](QGraphicsPathItem *item, const QColor &c) {
        if (item) item->setBrush(c);
    };
    setLeaf(m_leafLeft,     leafColor);
    setLeaf(m_leafRight,    leafColor.darker(108));
    setLeaf(m_leafMidLeft,  leafColor.lighter(105));
    setLeaf(m_leafMidRight, leafColor.darker(115));
    setLeaf(m_leafTop,      leafColor.lighter(112));

    // Doniczka
    if (m_potBody) m_potBody->setBrush(potColor.darker(105));
    if (m_potRim)  m_potRim->setBrush(potColor.lighter(108));
    if (m_soilItem) m_soilItem->setBrush(potColor.darker(160));

    // Twarz
    if (m_eyeLeft)   m_eyeLeft->setBrush(accentColor.darker(180));
    if (m_eyeRight)  m_eyeRight->setBrush(accentColor.darker(180));
    if (m_mouthItem)
        m_mouthItem->setPen(QPen(accentColor.darker(150), 2.2,
                                  Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));

    // Kwiat
    const bool fl = showFlower;
    for (int i = 0; i < 5; ++i)
        if (m_flowerPetal[i]) m_flowerPetal[i]->setVisible(fl);

    // Fale gorąca
    for (auto *hw : {m_heatWaveLeft, m_heatWaveLeft2, m_heatWaveRight, m_heatWaveRight2})
        if (hw) { hw->setPen(QPen(accentColor, 2.2, Qt::SolidLine, Qt::RoundCap)); hw->setVisible(showHeatWaves); }

    // Księżyc
    if (m_moonItem)   m_moonItem->setVisible(showMoon);
    if (m_moonMask)   m_moonMask->setVisible(showMoon);
    if (m_starLeft)   m_starLeft->setVisible(showMoon);
    if (m_starRight)  m_starRight->setVisible(showMoon);
    if (m_starExtra1) m_starExtra1->setVisible(showMoon);
    if (m_starExtra2) m_starExtra2->setVisible(showMoon);

    // Pęknięcia
    if (m_crackItem1) m_crackItem1->setVisible(showCracks);
    if (m_crackItem2) m_crackItem2->setVisible(showCracks);

    // Krople
    for (int d = 0; d < 3; ++d)
        if (m_waterDrop[d]) m_waterDrop[d]->setVisible(showDrops);

    // Bazy kątów liści
    m_leafLeftBaseAngle  = leftLeafAngle;
    m_leafRightBaseAngle = rightLeafAngle;
    m_leafTopBaseAngle   = topLeafAngle;

    // Status
    if (m_statusLabel) {
        m_statusLabel->setText(statusText);
        m_statusLabel->setStyleSheet(QStringLiteral("QLabel { font-size: 36px; font-weight: bold; color: %1; }").arg(statusColor.name()));
    }

    updateAnimationFrame();
}


void PlantAvatar::applyOptimal()
{
    setStyleSheet("background-color: #e8f5e9; border-radius: 12px;");
    configureFace(true, false, false, false);
    applyPalette(QColor("#2E7D32"), QColor("#4CAF50"), QColor("#8D6E63"),
                 QColor("#66BB6A"), QColor("#1B1F2A"),
                 text("Stan optymalny", "Optimal state"), QColor("#2E7D32"),
                 -40, 35, 0, false, false, false, false, true);
    startPulseAnimation();
}

void PlantAvatar::applyDrought()
{
    setStyleSheet("background-color: #fff3e0; border-radius: 12px;");
    configureFace(false, true, false, false);
    applyPalette(QColor("#6D4C41"), QColor("#8B6914"), QColor("#A1887F"),
                 QColor("#FFB74D"), QColor("#E65100"),
                 text("Susza – podlej roślinę!", "Drought - water the plant!"), QColor("#E65100"),
                 -60, 52, -14, false, false, true, false, false);
    startPulseAnimation();
}

void PlantAvatar::applyDryAir()
{
    setStyleSheet("background-color: #e1f5fe; border-radius: 12px;");
    configureFace(false, true, false, false);
    applyPalette(QColor("#4B6B7A"), QColor("#A5D6A7"), QColor("#90A4AE"),
                 QColor("#90CAF9"), QColor("#0277BD"),
                 text("Suche powietrze", "Dry air"), QColor("#0277BD"),
                 -42, 34, -6, false, false, false, true, false);
    startPulseAnimation();
}

void PlantAvatar::applyOverheat()
{
    setStyleSheet("background-color: #fce4ec; border-radius: 12px;");
    configureFace(false, false, false, true);
    applyPalette(QColor("#B71C1C"), QColor("#FF8A65"), QColor("#8D6E63"),
                 QColor("#FF7043"), QColor("#B71C1C"),
                 text("Przegrzanie!", "Overheat!"), QColor("#B71C1C"),
                 -22, 18, 8, true, false, false, false, false);
    startPulseAnimation();
}

void PlantAvatar::applyNight()
{
    setStyleSheet("background-color: #1a1a2e; border-radius: 12px;");
    configureFace(false, false, true, false);
   
    if (m_moonMask) m_moonMask->setBrush(QColor("#1a1a2e"));
    applyPalette(QColor("#90CAF9"), QColor("#4FC3F7"), QColor("#263238"),
                 QColor("#1565C0"), QColor("#B0BEC5"),
                 text("Tryb nocny", "Night mode"), QColor("#90CAF9"),
                 -26, 22, 0, false, true, false, false, false);
    startPulseAnimation();
}


void PlantAvatar::updateAnimationFrame()
{
    if (!m_plantGroup) return;

    const qreal t    = m_animationPhase;
    const qreal slow = std::sin(t);
    const qreal med  = std::sin(t * 1.6);
    const qreal fast = std::sin(t * 2.4);

    qreal sway = 0, scale = 1.0, leafNudge = 0;

    switch (m_state) {
    case State::Optimal:
        sway      = slow * 1.2;
        scale     = 1.0 + med * 0.013;
        leafNudge = fast * 1.2;
        break;
    case State::Drought:
        sway      = slow * 2.0 + fast * 1.0;
        scale     = 1.0 + med * 0.006;
        leafNudge = 3.0 + fast * 2.5;          
        break;
    case State::DryAir:
        sway      = slow * 1.4;
        scale     = 1.0 + med * 0.010;
        leafNudge = fast * 0.8;
        break;
    case State::Overheat:
        sway      = fast * 1.2;
        scale     = 1.0 + fast * 0.012;
        leafNudge = fast * 2.2;
        break;
    case State::Night:
        sway      = slow * 0.5;
        scale     = 0.99 + med * 0.007;
        leafNudge = fast * 0.5;
        break;
    }

    m_plantGroup->setRotation(sway);
    m_plantGroup->setScale(scale);

    
    if (m_leafLeft)     m_leafLeft->setRotation(m_leafLeftBaseAngle  + leafNudge
                                                 - (m_state == State::Drought ? 8.0 : 0.0));
    if (m_leafRight)    m_leafRight->setRotation(m_leafRightBaseAngle - leafNudge
                                                 + (m_state == State::Overheat ? 3.0 : 0.0));
    if (m_leafMidLeft)  m_leafMidLeft->setRotation(-52.0 + fast * 1.5);
    if (m_leafMidRight) m_leafMidRight->setRotation( 44.0 - fast * 1.5);
    if (m_leafTop)      m_leafTop->setRotation(m_leafTopBaseAngle + slow * 2.0
                                               + (m_state == State::Night ? -2.0 : 0.0));

    if (m_leafLeft)
        for (auto *v : m_leafVeinsLeft)
            v->setRotation(m_leafLeft->rotation());

    
    auto syncMidrib = [](QGraphicsPathItem *leaf, QGraphicsPathItem *midrib) {
        if (leaf && midrib) midrib->setRotation(leaf->rotation());
    };
    syncMidrib(m_leafLeft,     m_leafLeftMidrib);
    syncMidrib(m_leafRight,    m_leafRightMidrib);
    syncMidrib(m_leafMidLeft,  m_leafMidLeftMidrib);
    syncMidrib(m_leafMidRight, m_leafMidRightMidrib);
    syncMidrib(m_leafTop,      m_leafTopMidrib);

   
    if (m_potShadowItem)
        m_potShadowItem->setOpacity(m_state == State::Night ? 0.18 : 0.28);

   
    if (m_moonItem)
        m_moonItem->setOpacity(m_state == State::Night ? 0.92 : 0.0);
    if (m_moonMask)
        m_moonMask->setOpacity(m_state == State::Night ? 1.0  : 0.0);

    if (m_starLeft)
        m_starLeft->setOpacity(m_state == State::Night
                               ? 0.6 + std::sin(t * 4.0) * 0.25 : 0.0);
    if (m_starRight)
        m_starRight->setOpacity(m_state == State::Night
                                ? 0.5 + std::sin(t * 3.5) * 0.25 : 0.0);
    if (m_starExtra1)
        m_starExtra1->setOpacity(m_state == State::Night
                                 ? 0.45 + std::sin(t * 5.0) * 0.2 : 0.0);
    if (m_starExtra2)
        m_starExtra2->setOpacity(m_state == State::Night
                                 ? 0.55 + std::sin(t * 4.5) * 0.2 : 0.0);

   
    const qreal heatAlpha = m_state == State::Overheat
                            ? 0.7 + std::sin(t * 5.0) * 0.2 : 0.0;
    if (m_heatWaveLeft)   m_heatWaveLeft->setOpacity(heatAlpha);
    if (m_heatWaveLeft2)  m_heatWaveLeft2->setOpacity(heatAlpha * 0.75);
    if (m_heatWaveRight)  m_heatWaveRight->setOpacity(heatAlpha);
    if (m_heatWaveRight2) m_heatWaveRight2->setOpacity(heatAlpha * 0.75);

    
    if (m_state == State::DryAir) {
        for (int d = 0; d < 3; ++d) {
            if (!m_waterDrop[d]) continue;
            
            qreal dropPhase = std::fmod(t * 0.6 + d * 0.7, kPi * 2.0);
            qreal dropY     = (dropPhase / (kPi * 2.0)) * 120.0;
            qreal alpha     = 1.0 - dropY / 120.0;
            m_waterDrop[d]->setPos((d - 1) * 22.0, -80.0 + dropY);
            m_waterDrop[d]->setOpacity(alpha * 0.8);
        }
    }

    
    if (m_state == State::Optimal) {
        qreal petalScale = 1.0 + fast * 0.04;
        for (int i = 0; i < 5; ++i)
            if (m_flowerPetal[i])
                m_flowerPetal[i]->setScale(petalScale);
    }
}


void PlantAvatar::startPulseAnimation()
{
    if (!m_animationTimer) {
        m_animationTimer = new QTimer(this);
        connect(m_animationTimer, &QTimer::timeout, this, [this]() {
            m_animationPhase += 0.04;
            if (m_animationPhase > kPi * 2.0)
                m_animationPhase -= kPi * 2.0;
            updateAnimationFrame();
        });
    }
    if (!m_animationTimer->isActive())
        m_animationTimer->start(16);
    updateAnimationFrame();
}

void PlantAvatar::stopAnimation()
{
    if (m_animationTimer)
        m_animationTimer->stop();
}