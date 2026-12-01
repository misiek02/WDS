#ifndef PROXIMITYVIEW_HH
#define PROXIMITYVIEW_HH

#include "rovertelemetry.hh"

#include <QWidget>

/**
 * @file proximityview.hh
 * @brief Rover-centred view of the lidar scan and the ToF range finders
 */

/**
 * @brief Left: a polar plot centred on the rover, forward pointing up, with the lidar scan,
 * the free space it outlines and the ToF beams. Right: one bar per ToF sensor.
 * The nearest blocking obstacle is called out under the plot.
 */
class ProximityView : public QWidget
{
    Q_OBJECT
public:
    explicit ProximityView(QWidget *parent = nullptr);

    QSize sizeHint() const override { return {520, 300}; }
    QSize minimumSizeHint() const override { return {360, 220}; }

public slots:
    void setHello(const RoverHello &hello);
    void setTelemetry(const RoverTelemetry &frame);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    void drawPolar(QPainter &p, const QRectF &area) const;
    void drawTofBars(QPainter &p, const QRectF &area) const;

    RoverHello m_hello;
    RoverTelemetry m_frame;
    bool m_hasHello = false;
    bool m_hasFrame = false;
};

#endif // PROXIMITYVIEW_HH
