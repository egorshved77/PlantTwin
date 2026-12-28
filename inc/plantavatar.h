/**
 * @file plantavatar.h
 * @brief Wizualizacja graficzna stanu rośliny.
 * 
 * Rysuje roślinę z różnymi stanami 
 * oraz animacjami pulsowania i falowania.
 */

#pragma once

#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsItemGroup>
#include <QLabel>
#include <QTimer>
#include <QList>

#include "serialmanager.h" 

class PlantAvatar : public QWidget
{
    Q_OBJECT
public:
    enum class UiLanguage { Polish, English };
    enum class State { Optimal, Drought, DryAir, Overheat, Night };

    /** @brief Konstruktor - tworzy scenę z grafiką rośliny.
        \param[in] parent -- widget rodzica (domyślnie nullptr) */
    explicit PlantAvatar(QWidget *parent = nullptr);
    
    /** @brief Destruktor niszczy scenę i obiekty graficzne. */
    ~PlantAvatar();

    /**
     * @brief Aktualizuje stan wizualizacji rośliny na podstawie danych z sensorów.
     * 
     * \param[in] data -- dane z czujników 
     * \param[in] droughtThreshold -- próg suszy dla wilgoćności gleby (%)
     * \param[in] overheatThreshold -- próg przegrzania dla temperatury (°C)
     * \param[in] airHumidityThreshold -- próg suchego powietrza (%)
     * \param[in] nightThreshold -- próg nocy dla oświetlenia (lx)
     */
    void updateState(const SensorData &data,
                     int droughtThreshold,
                     int overheatThreshold,
                     int airHumidityThreshold,
                     int nightThreshold);

    /** @brief Zmienia język UI .
        \param[in] language -- język UI (Polish lub English) */
    void setLanguage(UiLanguage language);

protected:
    /** @brief Obsługuje zmianę rozmiaru widoku.
        \param[in] event -- zdarzenie zmiany rozmiaru */
    void resizeEvent(QResizeEvent *event) override;

private:
    // ── Język i stan 
    UiLanguage m_language = UiLanguage::Polish;
    State      m_state    = State::Optimal;

    /** @brief Zwraca tekst w wybranym języku.
        \param[in] pl -- tekst polski
        \param[in] en -- tekst angielski
        \return tekst w aktualnie wybranym języku */
    QString text(const QString &pl, const QString &en) const;

    /** @brief Tworzy scenę graficzną z rysunkiem rośliny. */
    void buildPlantScene();
    
    /** @brief Przystosowuje scenę do aktualnego rozmiaru widoku. */
    void fitSceneToView();
    
    /** @brief Aplikuje aktualny stan do wizualizacji rośliny. */
    void applyCurrentState();
    
    /** @brief Konfiguruje minę rośliny .
        \param[in] happy -- czy wyraż szczęśliwy
        \param[in] tired -- czy wyraż zmęczony
        \param[in] asleep -- czy zasnął (oczy zamknięte)
        \param[in] angry -- czy wyraż zły */
    void configureFace(bool happy, bool tired, bool asleep, bool angry);

    /** @brief Aplikuje kolorystykę i elementy graficzne dla danego stanu.
        \param[in] stemColor -- kolor łodygi
        \param[in] leafColor -- kolor liści
        \param[in] potColor -- kolor doniczki
        \param[in] glowColor -- kolor światła otoczenia
        \param[in] accentColor -- kolor akcentów
        \param[in] statusText -- tekst statusu
        \param[in] statusColor -- kolor statusu
        \param[in] leftLeafAngle -- kąt lewego liścia 
        \param[in] rightLeafAngle -- kąt prawego liścia 
        \param[in] topLeafAngle -- kąt górnego liścia 
        \param[in] showHeatWaves -- czy pokażywć fale ciećła
        \param[in] showMoon -- czy pokażywć księżyc
        \param[in] showCracks -- czy pokażywć pęknięcia
        \param[in] showDrops -- czy pokażywć krople wody
        \param[in] showFlower -- czy pokażywć kwiat */
    void applyPalette(const QColor &stemColor,
                      const QColor &leafColor,
                      const QColor &potColor,
                      const QColor &glowColor,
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
                      bool showFlower);

    /** @brief Stosuje wygląd dla stanu Optimal. */
    void applyOptimal();
    
    /** @brief Stosuje wygląd dla stanu Drough. */
    void applyDrought();
    
    /** @brief Stosuje wygląd dla stanu DryAir . */
    void applyDryAir();
    
    /** @brief Stosuje wygląd dla stanu Overheat. */
    void applyOverheat();
    
    /** @brief Stosuje wygląd dla stanu Night. */
    void applyNight();

    /** @brief Aktualizuje jedną klatkę animacji. */
    void updateAnimationFrame();
    
    /** @brief Uruchamia animację pulsowania rośliny. */
    void startPulseAnimation();
    
    /** @brief Zatrzymuje bieżącą animację. */
    void stopAnimation();

    // Widok i scena 
    QGraphicsView  *m_graphicsView = nullptr;
    QGraphicsScene *m_scene        = nullptr;
    QLabel         *m_statusLabel  = nullptr;

    //Nocne elementy
    QGraphicsEllipseItem *m_moonItem   = nullptr;
    QGraphicsEllipseItem *m_moonMask   = nullptr;   
    QGraphicsEllipseItem *m_starLeft   = nullptr;
    QGraphicsEllipseItem *m_starRight  = nullptr;
    QGraphicsEllipseItem *m_starExtra1 = nullptr;
    QGraphicsEllipseItem *m_starExtra2 = nullptr;

    //Grupa rośliny
    QGraphicsItemGroup   *m_plantGroup     = nullptr;
    QGraphicsEllipseItem *m_potShadowItem  = nullptr;

    // Doniczka 
    QGraphicsPolygonItem *m_potBody  = nullptr;
    QGraphicsPolygonItem *m_potShine = nullptr;
    QGraphicsEllipseItem *m_potRim   = nullptr;
    QGraphicsEllipseItem *m_soilItem = nullptr;

    // Pęknięcia
    QGraphicsPathItem *m_crackItem1 = nullptr;
    QGraphicsPathItem *m_crackItem2 = nullptr;

    // Łodyga 
    QGraphicsPathItem *m_stemItem      = nullptr;
    QGraphicsPathItem *m_stemHighlight = nullptr;

    // Liście 
    QGraphicsPathItem *m_leafLeft          = nullptr;
    QGraphicsPathItem *m_leafLeftMidrib    = nullptr;
    QGraphicsPathItem *m_leafRight         = nullptr;
    QGraphicsPathItem *m_leafRightMidrib   = nullptr;
    QGraphicsPathItem *m_leafMidLeft       = nullptr;
    QGraphicsPathItem *m_leafMidLeftMidrib = nullptr;
    QGraphicsPathItem *m_leafMidRight      = nullptr;
    QGraphicsPathItem *m_leafMidRightMidrib= nullptr;
    QGraphicsPathItem *m_leafTop           = nullptr;
    QGraphicsPathItem *m_leafTopMidrib     = nullptr;

    // Żyłki boczne 
    QList<QGraphicsPathItem *> m_leafVeinsLeft;

    // Kwiat
    QGraphicsPathItem    *m_flowerPetal[5] = {};

    // Twarz
    QGraphicsEllipseItem *m_eyeLeft      = nullptr;
    QGraphicsEllipseItem *m_eyeRight     = nullptr;
    QGraphicsEllipseItem *m_eyeShineLeft = nullptr;   
    QGraphicsEllipseItem *m_eyeShineRight= nullptr;
    QGraphicsEllipseItem *m_blushLeft    = nullptr;   
    QGraphicsEllipseItem *m_blushRight   = nullptr;
    QGraphicsPathItem    *m_mouthItem    = nullptr;

    // Fale gorąca
    QGraphicsPathItem *m_heatWaveLeft   = nullptr;
    QGraphicsPathItem *m_heatWaveLeft2  = nullptr;
    QGraphicsPathItem *m_heatWaveRight  = nullptr;
    QGraphicsPathItem *m_heatWaveRight2 = nullptr;

    // Krople wody 
    QGraphicsPathItem *m_waterDrop[3] = {};

    // Animacja
    QTimer *m_animationTimer = nullptr;
    qreal   m_animationPhase = 0.0;

    qreal m_leafLeftBaseAngle  = -40.0;
    qreal m_leafRightBaseAngle =  35.0;
    qreal m_leafTopBaseAngle   =   0.0;
};