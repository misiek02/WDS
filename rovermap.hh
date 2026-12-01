#ifndef ROVERMAP_HH
#define ROVERMAP_HH

#include "rovertelemetry.hh"

#include <QHash>
#include <QSet>
#include <QWidget>

/**
 * @file rovermap.hh
 * @brief Top-down map of the rover simulator's world
 */

/**
 * @brief Top-down world map: rover pose and trail, planned route, current lidar scan,
 * obstacles mapped so far, samples recognised by the camera and the other rovers.
 *
 * Wheel zooms around the cursor, dragging pans, double-click fits the world again.
 */
class RoverMap : public QWidget
{
    Q_OBJECT
public:
    explicit RoverMap(QWidget *parent = nullptr);

    QSize sizeHint() const override { return {640, 520}; }
    QSize minimumSizeHint() const override { return {320, 260}; }

public slots:
    void setHello(const RoverHello &hello);
    void setTelemetry(const RoverTelemetry &frame);
    /** @brief Forgets the trail, the mapped obstacles and the samples seen so far. */
    void clearMemory();

protected:
    void paintEvent(QPaintEvent *) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    struct KnownSample {
        RoverSample sample;
        bool collected = false;
    };

    QTransform worldToScreen() const;
    void drawGrid(QPainter &p, const QTransform &t) const;
    void drawLegend(QPainter &p) const;
    void drawEmpty(QPainter &p) const;

    RoverHello m_hello;
    bool m_hasHello = false;
    RoverTelemetry m_frame;
    bool m_hasFrame = false;
    QVector<QPointF> m_trail;
    QSet<quint32> m_mapped;                  ///< Lidar hits so far, 0.1 m cells (x << 16 | y)
    QHash<QString, KnownSample> m_samples;   ///< Every sample the camera has recognised

    double m_zoom = 1.0;                     ///< Multiplies the fit-to-world scale
    QPointF m_pan;                           ///< Screen-space offset [px]
    QPoint m_dragFrom;
    bool m_dragging = false;
};

#endif // ROVERMAP_HH
