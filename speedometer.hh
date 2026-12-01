#ifndef SPEEDOMETER_HH
#define SPEEDOMETER_HH

#include <QWidget>
#include <QTimer>

/**
 * @file speedometer.hh
 * @brief Definition of the Speedometer class
 */

/**
 * @brief Arc gauge showing robot speed in mm/s (0-100)
 */
class Speedometer : public QWidget {
    Q_OBJECT
public:
    explicit Speedometer(QWidget *parent = nullptr);
    /**
     * @brief setSpeed sets the speed
     * @param speed - speed parameter
     */
    void setSpeed(int speed);

    /**
     * @brief Changes the dial scale (default 0–100 mm/s)
     * @param max - full-scale value
     * @param tickStep - spacing of the small ticks (every second tick is major)
     * @param labelStep - spacing of the numbers around the dial
     * @param unit - unit shown under the readout
     * @param decimals - decimals of the readout
     */
    void setScale(double max, double tickStep, double labelStep, const QString &unit, int decimals);

    QSize sizeHint() const override { return {320, 240}; }

private slots:
    /**
     * @brief updateNeedle eases the displayed value towards the latest reading
     */
    void updateNeedle();
public slots:
    /**
     * @brief Sets the speed
     * @param value - the speed data from signal
     */
    void setSpeedValue(float value);

protected:
    /**
     * @brief paintEvent draws the gauge
     */
    void paintEvent(QPaintEvent *) override;

private:
    QTimer *m_timer;
    double m_speed;     ///< latest reading (signed)
    double m_shown;     ///< value currently drawn (eased)
    double m_max = 100;
    double m_tickStep = 5;
    double m_labelStep = 20;
    QString m_unit = "mm/s";
    int m_decimals = 0;
};

#endif // SPEEDOMETER_HH
