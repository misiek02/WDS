#include "accelerationchart.hh"
#include "theme.hh"

#include <QGraphicsLayout>
#include <QLegend>

AccelerationChart::AccelerationChart() {
    auto seriesPen = [](const QColor &c) {
        QPen pen(c, 2.0);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        return pen;
    };

    series = new QLineSeries();
    series->setPen(seriesPen(Theme::SeriesX));
    series->setName(tr("X axis"));

    series2 = new QLineSeries();
    series2->setPen(seriesPen(Theme::SeriesY));
    series2->setName(tr("Y axis"));

    chart = new QChart();
    chart->addSeries(series);
    chart->addSeries(series2);
    chart->setBackgroundVisible(false);
    chart->setPlotAreaBackgroundVisible(false);
    chart->setMargins(QMargins(0, 4, 10, 0));
    chart->layout()->setContentsMargins(0, 0, 0, 0);
    chart->setAnimationOptions(QChart::NoAnimation);

    QLegend *legend = chart->legend();
    legend->setVisible(true);
    legend->setAlignment(Qt::AlignBottom);
    legend->setContentsMargins(0, 6, 0, 0);
    legend->setLabelColor(Theme::TextMuted);
    legend->setFont(Theme::font(12));
    legend->setMarkerShape(QLegend::MarkerShapeFromSeries);

    auto styleAxis = [](QAbstractAxis *axis) {
        axis->setLabelsColor(Theme::TextMuted);
        axis->setLabelsFont(Theme::numberFont(11, QFont::Normal));
        axis->setTitleBrush(Theme::TextMuted);
        axis->setTitleFont(Theme::font(11));
        axis->setLinePen(QPen(Theme::Border, 1));
        axis->setGridLinePen(QPen(Theme::Grid, 1));
        axis->setMinorGridLineVisible(false);
    };

    axisX = new QValueAxis;
    axisX->setRange(-10.0, 0.0);
    axisX->setTickCount(6);
    axisX->setLabelFormat("%d s");
    styleAxis(axisX);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    series2->attachAxis(axisX);

    axisY = new QValueAxis;
    axisY->setLabelFormat("%.1f");
    axisY->setRange(-1.0f, 1.0f);
    axisY->setTickCount(5);
    styleAxis(axisY);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    series2->attachAxis(axisY);

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setFrameShape(QFrame::NoFrame);
    chartView->setBackgroundBrush(Theme::Panel);
    chartView->setStyleSheet("background: transparent");
}

QChartView* AccelerationChart::getChartView() {
    return chartView;
}

void AccelerationChart::updateData() {
    redraw();
}

void AccelerationChart::push(QVector<QPointF> &buf, float value) {
    value = qBound(-19.62f, value, 19.62f);
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    buf.append(QPointF(double(now), value));
    while (!buf.isEmpty() && buf.first().x() < now - 10500)
        buf.removeFirst();
    redraw();
}

void AccelerationChart::redraw() {
    const double now = double(QDateTime::currentMSecsSinceEpoch());
    auto shifted = [now](const QVector<QPointF> &buf) {
        QList<QPointF> pts;
        pts.reserve(buf.size());
        for (const QPointF &p : buf)
            pts.append(QPointF((p.x() - now) / 1000.0, p.y()));
        return pts;
    };
    series->replace(shifted(bufX));
    series2->replace(shifted(bufY));
}

void AccelerationChart::setXValue(float value){
    push(bufX, value);
}

void AccelerationChart::setYValue(float value){
    push(bufY, value);
}
