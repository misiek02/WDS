#ifndef ACCELERATIONCHART_HH
#define ACCELERATIONCHART_HH

#include <QObject>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include <QTimer>
#include <QDateTime>
#include <QVector>
#include <QPointF>

class AccelerationChart : public QObject {
    Q_OBJECT

public:
    AccelerationChart();
    QChartView *getChartView();

private slots:
    void updateData();
public slots:
    /**
     * @brief Sets the acceleration in X axis
     * @param value - acceleration in X axis
     */
    void setXValue(float value);

    /**
     * @brief Sets the acceleration in Y axis
     * @param value - acceleration in Y axis
     */
    void setYValue(float value);


private:
    QChart *chart; /**< Chart object variable*/
    QLineSeries *series;/**< First line on graph variable*/
    QLineSeries *series2;/**< Second line on graph variable*/
    QValueAxis *axisX;/**< Time axis, seconds relative to now (-10..0) */
    QValueAxis *axisY;/**< Horisontal axis variable*/
    QChartView *chartView;/**< Chart display variable*/
    QTimer *timer;/**< Time variable*/
    QDateTime startTime; //**< Declaration of startTime variable*/
    QVector<QPointF> bufX; /**< (epoch ms, value) samples for X */
    QVector<QPointF> bufY; /**< (epoch ms, value) samples for Y */
    void push(QVector<QPointF> &buf, float value);
    void redraw();
};

#endif // ACCELERATIONCHART_HH
