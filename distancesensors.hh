#ifndef DISTANCESENSORS_HH
#define DISTANCESENSORS_HH

#include <QWidget>

class QLabel;

/**
 * @file distancesensors.hh
 * @brief Definition of the DistanceSensors class
 */

/**
 * @brief Top view of the robot with its three distance sensors, plus the pose readout
 *
 * The distance diagram is the widget itself; the pose readout (X, Y, angle)
 * is a separate child returned by poseWidget() so it can sit in its own panel.
 */
class DistanceSensors : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructs a DistanceSensors object
     * @param parent - the parent widget
     */
    explicit DistanceSensors(QWidget *parent = nullptr);
    ~DistanceSensors() override;

    /** @brief Widget with the X, Y and angle readouts. */
    QWidget *poseWidget() const { return m_pose; }

    QSize sizeHint() const override { return {360, 260}; }

public slots:
    /** @brief Sets the Sharp (front) sensor value [cm] */
    void setSharpValue(int value);
    /** @brief Sets the ToF1 (left) sensor value [cm] */
    void setTof1Value(int value);
    /** @brief Sets the ToF2 (right) sensor value [cm] */
    void setTof2Value(int value);
    /** @brief Sets the X coordinate value [m] */
    void setXValue(float value);
    /** @brief Sets the Y coordinate value [m] */
    void setYValue(float value);
    /** @brief Sets the angle value [rad] */
    void setAngleValue(float value);

signals:
    /**
     * @brief Emitted when a sensor value changes
     * @param newValue - the new sensor value
     */
    void valueChanged(int newValue);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_front = 4;
    int m_left = 2;
    int m_right = 2;
    QWidget *m_pose;
    QLabel *m_x;
    QLabel *m_y;
    QLabel *m_angle;
};

#endif // DISTANCESENSORS_HH
