#include "proximityview.hh"
#include "theme.hh"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {

QColor withAlpha(QColor c, double a)
{
    c.setAlphaF(a);
    return c;
}

/** Red when closer than 25 % of the range, amber under 50 %, accent otherwise. */
QColor rangeColor(double fraction)
{
    if (fraction < 0.25)
        return Theme::Stopped;
    if (fraction < 0.5)
        return Theme::SeriesY;
    return Theme::Accent;
}

QString metres(double value)
{
    return QString::number(value, 'f', value < 10 ? 2 : 1);
}

}

ProximityView::ProximityView(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void ProximityView::setHello(const RoverHello &hello)
{
    m_hello = hello;
    m_hasHello = true;
    update();
}

void ProximityView::setTelemetry(const RoverTelemetry &frame)
{
    m_frame = frame;
    m_hasFrame = true;
    update();
}

void ProximityView::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    if (!m_hasHello || !m_hasFrame) {
        p.setPen(Theme::TextMuted);
        p.setFont(Theme::font(12));
        p.drawText(rect(), Qt::AlignCenter, tr("No sensor data"));
        return;
    }
    const double barsWidth = qBound(150.0, width() * 0.38, 230.0);
    drawPolar(p, QRectF(0, 0, width() - barsWidth - 16, height()));
    drawTofBars(p, QRectF(width() - barsWidth, 0, barsWidth, height()));
}

void ProximityView::drawPolar(QPainter &p, const QRectF &area) const
{
    const RoverTelemetry &f = m_frame;
    const double range = m_hello.lidarRange > 0 ? m_hello.lidarRange : 10.0;
    const double footer = 34;
    const double radius = qMin(area.width(), area.height() - footer) / 2 - 4;
    const QPointF c(area.center().x(), area.top() + 4 + radius);
    const double scale = radius / range;
    // Rover frame -> screen: X forward = up, Y left = left.
    auto toScreen = [&](QPointF local) { return QPointF(c.x() - local.y() * scale, c.y() - local.x() * scale); };
    auto polar = [&](double bearing, double distance) {
        return toScreen(QPointF(qCos(bearing), qSin(bearing)) * distance);
    };

    // Rings every quarter of the lidar range
    p.setFont(Theme::numberFont(10, QFont::Normal));
    for (int i = 1; i <= 4; ++i) {
        const double r = radius * i / 4;
        p.setPen(QPen(i == 4 ? Theme::Border : Theme::Grid, 1));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(c, r, r);
        p.setPen(Theme::TextFaint);
        p.drawText(QPointF(c.x() + 4, c.y() - r + 11), QString("%1 m").arg(range * i / 4, 0, 'g', 3));
    }
    p.setPen(QPen(Theme::Grid, 1));
    p.drawLine(QPointF(c.x(), c.y() - radius), QPointF(c.x(), c.y() + radius));
    p.drawLine(QPointF(c.x() - radius, c.y()), QPointF(c.x() + radius, c.y()));

    // Camera field of view
    if (m_hello.cameraFov > 0) {
        const double r = qMin(m_hello.cameraRange, range) * scale;
        const double startDeg = 90 - qRadiansToDegrees(m_hello.cameraFov / 2);
        QPainterPath wedge;
        wedge.moveTo(c);
        wedge.arcTo(QRectF(c.x() - r, c.y() - r, 2 * r, 2 * r), startDeg, qRadiansToDegrees(m_hello.cameraFov));
        wedge.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(withAlpha(Theme::Accent, 0.05));
        p.drawPath(wedge);
    }

    // Free space outlined by the scan, then the hits
    const int rays = f.lidar.size();
    if (rays > 2) {
        QPolygonF free;
        for (int i = 0; i < rays; ++i)
            free << polar(2 * M_PI * i / rays, f.lidar[i].value_or(range));
        p.setPen(Qt::NoPen);
        p.setBrush(withAlpha(Theme::Accent, 0.10));
        p.drawPolygon(free);
        for (int i = 0; i < rays; ++i) {
            if (!f.lidar[i])
                continue;
            const QChar kind = f.lidarKind(i);
            p.setBrush(kind == 'b' ? Theme::TextMuted : kind == 's' ? Theme::SeriesY : Theme::Stopped);
            p.drawEllipse(polar(2 * M_PI * i / rays, *f.lidar[i]), 2.2, 2.2);
        }
    }

    // Rover body
    const double hl = m_hello.length / 2, hw = m_hello.width / 2;
    QPolygonF body({toScreen({hl, hw}), toScreen({-hl, hw}), toScreen({-hl, -hw}), toScreen({hl, -hw})});
    p.setPen(QPen(Theme::Text, 1));
    p.setBrush(withAlpha(Theme::Accent, 0.85));
    p.drawPolygon(body);

    // ToF beams
    for (int i = 0; i < m_hello.tof.size() && i < f.tof.size(); ++i) {
        const RoverTofSpec &s = m_hello.tof[i];
        const QPointF from = toScreen(s.mount);
        const double d = f.tof[i].value_or(s.range);
        const QPointF to = toScreen(s.mount + QPointF(qCos(s.angle), qSin(s.angle)) * d);
        const QColor color = f.tof[i] ? rangeColor(d / s.range) : Theme::TextFaint;
        if (s.fov > 0) {
            QPolygonF cone({from, toScreen(s.mount + QPointF(qCos(s.angle - s.fov / 2), qSin(s.angle - s.fov / 2)) * d),
                            toScreen(s.mount + QPointF(qCos(s.angle + s.fov / 2), qSin(s.angle + s.fov / 2)) * d)});
            p.setPen(Qt::NoPen);
            p.setBrush(withAlpha(color, f.tof[i] ? 0.18 : 0.06));
            p.drawPolygon(cone);
        }
        p.setPen(QPen(color, f.tof[i] ? 2 : 1, f.tof[i] ? Qt::SolidLine : Qt::DotLine, Qt::RoundCap));
        p.drawLine(from, to);
        if (f.tof[i]) {
            p.setPen(Qt::NoPen);
            p.setBrush(color);
            p.drawEllipse(to, 3, 3);
        }
    }

    // Nearest blocking obstacle
    const RoverObstacle *nearest = nullptr;
    for (const RoverObstacle &o : f.obstacles)
        if (o.blocking && (!nearest || o.distance < nearest->distance))
            nearest = &o;
    const QRectF text(area.left(), area.bottom() - footer + 8, area.width(), footer - 8);
    p.setFont(Theme::font(12));
    if (nearest) {
        const QColor color = rangeColor(nearest->distance / range);
        p.setPen(QPen(color, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(polar(nearest->bearing, nearest->distance), 6, 6);
        const QString who = nearest->kind == "boundary" ? tr("world edge") : QString("%1 %2").arg(nearest->kind, nearest->name);
        p.setPen(Theme::TextMuted);
        const QString line = tr("Nearest: %1 · %2 m · %3°")
                                 .arg(who, metres(nearest->distance))
                                 .arg(qRound(qRadiansToDegrees(nearest->bearing)));
        p.drawText(text, Qt::AlignHCenter | Qt::AlignTop,
                   QFontMetrics(p.font()).elidedText(line, Qt::ElideRight, int(text.width())));
    } else {
        p.setPen(Theme::TextMuted);
        p.drawText(text, Qt::AlignHCenter | Qt::AlignTop, tr("No obstacle within lidar range"));
    }
}

void ProximityView::drawTofBars(QPainter &p, const QRectF &area) const
{
    const int n = m_hello.tof.size();
    if (n == 0)
        return;
    const double rowH = qMin(46.0, area.height() / n);
    const double top = area.top() + (area.height() - rowH * n) / 2;
    for (int i = 0; i < n; ++i) {
        const RoverTofSpec &s = m_hello.tof[i];
        const std::optional<double> value = i < m_frame.tof.size() ? m_frame.tof[i] : std::nullopt;
        const QRectF row(area.left(), top + i * rowH, area.width(), rowH);

        p.setFont(Theme::font(12));
        p.setPen(Theme::TextMuted);
        p.drawText(QRectF(row.left(), row.top(), row.width(), 18), Qt::AlignLeft | Qt::AlignVCenter, s.name);
        p.setFont(Theme::numberFont(13, QFont::DemiBold));
        p.setPen(value ? Theme::Text : Theme::TextFaint);
        p.drawText(QRectF(row.left(), row.top(), row.width(), 18), Qt::AlignRight | Qt::AlignVCenter,
                   value ? metres(*value) + " m" : QString("> %1 m").arg(metres(s.range)));

        // Bar fills from the left as the obstacle gets closer.
        const QRectF track(row.left(), row.top() + 22, row.width(), 6);
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Track);
        p.drawRoundedRect(track, 3, 3);
        if (value) {
            const double frac = qBound(0.0, 1.0 - *value / s.range, 1.0);
            QRectF fill = track;
            fill.setWidth(qMax(6.0, track.width() * frac));
            p.setBrush(rangeColor(*value / s.range));
            p.drawRoundedRect(fill, 3, 3);
        }
    }
}
