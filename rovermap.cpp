#include "rovermap.hh"
#include "theme.hh"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>
#include <QtMath>

namespace {

constexpr double kCell = 0.1;          // mapped-obstacle grid [m]
constexpr int kMaxTrail = 6000;
constexpr double kTrailStep = 0.05;    // [m]

QColor withAlpha(QColor c, double a)
{
    c.setAlphaF(a);
    return c;
}

quint32 cellKey(QPointF p)
{
    const auto x = quint32(qint32(qFloor(p.x() / kCell)) + 32768) & 0xffff;
    const auto y = quint32(qint32(qFloor(p.y() / kCell)) + 32768) & 0xffff;
    return x << 16 | y;
}

QPointF cellCentre(quint32 key)
{
    const int x = int(key >> 16) - 32768;
    const int y = int(key & 0xffff) - 32768;
    return {(x + 0.5) * kCell, (y + 0.5) * kCell};
}

/** Rotated rectangle (rover footprint) in world coordinates. */
QPolygonF footprint(QPointF centre, double heading, double length, double width)
{
    const QPointF f(qCos(heading), qSin(heading));
    const QPointF l(-f.y(), f.x());
    const QPointF hf = f * (length / 2), hl = l * (width / 2);
    return QPolygonF({centre + hf + hl, centre - hf + hl, centre - hf - hl, centre + hf - hl});
}

}

RoverMap::RoverMap(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(false);
    setCursor(Qt::OpenHandCursor);
}

void RoverMap::setHello(const RoverHello &hello)
{
    const bool newWorld = !m_hasHello || hello.worldMin != m_hello.worldMin || hello.worldMax != m_hello.worldMax;
    m_hello = hello;
    m_hasHello = true;
    if (newWorld)
        clearMemory();
    update();
}

void RoverMap::clearMemory()
{
    m_trail.clear();
    m_mapped.clear();
    m_samples.clear();
    update();
}

void RoverMap::setTelemetry(const RoverTelemetry &frame)
{
    // A different rover was selected: its trail starts over.
    if (m_hasFrame && frame.rover != m_frame.rover)
        m_trail.clear();
    m_frame = frame;
    m_hasFrame = true;

    if (m_trail.isEmpty() || QLineF(m_trail.last(), frame.position).length() > kTrailStep) {
        m_trail.append(frame.position);
        if (m_trail.size() > kMaxTrail)
            m_trail.remove(0, m_trail.size() - kMaxTrail);
    }

    // Map every non-boundary lidar hit (the walls are already drawn as the world edge).
    if (m_hasHello && frame.lidar.size() > 0) {
        const QPointF f(qCos(frame.heading), qSin(frame.heading));
        const QPointF l(-f.y(), f.x());
        const QPointF origin = frame.position + f * m_hello.lidarMount.x() + l * m_hello.lidarMount.y();
        const int rays = frame.lidar.size();
        for (int i = 0; i < rays; ++i) {
            if (!frame.lidar[i] || frame.lidarKind(i) == 'b')
                continue;
            const double a = frame.heading + 2 * M_PI * i / rays;
            m_mapped.insert(cellKey(origin + QPointF(qCos(a), qSin(a)) * *frame.lidar[i]));
        }
    }

    for (const RoverSample &s : frame.samples)
        m_samples[s.name] = {s, false};
    for (const QString &name : frame.cargo)
        if (m_samples.contains(name))
            m_samples[name].collected = true;
    update();
}

QTransform RoverMap::worldToScreen() const
{
    QRectF world(m_hello.worldMin, m_hello.worldMax);
    if (!m_hasHello || world.width() <= 0 || world.height() <= 0)
        world = QRectF(-10, -10, 20, 20);
    const QRectF area = QRectF(rect()).adjusted(16, 16, -16, -30);
    const double scale = qMin(area.width() / world.width(), area.height() / world.height()) * m_zoom;
    QTransform t;
    t.translate(area.center().x() + m_pan.x(), area.center().y() + m_pan.y());
    t.scale(scale, -scale);  // world Y points up
    t.translate(-world.center().x(), -world.center().y());
    return t;
}

void RoverMap::drawGrid(QPainter &p, const QTransform &t) const
{
    const QRectF world(m_hello.worldMin, m_hello.worldMax);
    const double scale = t.m11();
    // 1 m grid, or 5 m when zoomed far out.
    const double step = scale < 12 ? 5.0 : 1.0;
    p.setPen(QPen(Theme::Grid, 1));
    for (double x = qCeil(world.left() / step) * step; x <= world.right(); x += step)
        p.drawLine(t.map(QPointF(x, world.top())), t.map(QPointF(x, world.bottom())));
    for (double y = qCeil(world.top() / step) * step; y <= world.bottom(); y += step)
        p.drawLine(t.map(QPointF(world.left(), y)), t.map(QPointF(world.right(), y)));
    // Origin axes
    p.setPen(QPen(Theme::Border, 1));
    p.drawLine(t.map(QPointF(0, world.top())), t.map(QPointF(0, world.bottom())));
    p.drawLine(t.map(QPointF(world.left(), 0)), t.map(QPointF(world.right(), 0)));
    // World edge
    p.setPen(QPen(Theme::TextFaint, 1.5));
    p.setBrush(Qt::NoBrush);
    p.drawPolygon(t.map(QPolygonF(world)));
    // Scale bar
    p.setFont(Theme::numberFont(11, QFont::Normal));
    const double barMetres = step;
    const QPointF a(16, height() - 14);
    const QPointF b = a + QPointF(barMetres * scale, 0);
    p.setPen(QPen(Theme::TextMuted, 1.5));
    p.drawLine(a, b);
    p.drawLine(a, a - QPointF(0, 4));
    p.drawLine(b, b - QPointF(0, 4));
    p.drawText(QPointF(b.x() + 6, a.y() + 4), QString("%1 m").arg(barMetres));
}

void RoverMap::drawLegend(QPainter &p) const
{
    struct Item { QColor color; QString text; bool ring; };
    const Item items[] = {
        {Theme::Accent, tr("rover"), false},
        {Theme::SeriesY, tr("blocking sample"), true},
        {Theme::TextMuted, tr("drive-over sample"), true},
        {Theme::Ok, tr("sample in reach"), true},
        {Theme::Stopped, tr("lidar obstacle"), false},
    };
    p.setFont(Theme::font(11));
    const QFontMetrics fm(p.font());
    int textWidth = 0;
    for (const Item &it : items)
        textWidth = qMax(textWidth, fm.horizontalAdvance(it.text));
    const double rowH = 17;
    const QRectF box(width() - textWidth - 44, 8, textWidth + 36, rowH * std::size(items) + 12);
    QColor bg = Theme::Panel;
    bg.setAlphaF(0.88);
    p.setPen(QPen(Theme::Border, 1));
    p.setBrush(bg);
    p.drawRoundedRect(box, 6, 6);
    for (int i = 0; i < int(std::size(items)); ++i) {
        const Item &it = items[i];
        const double y = box.top() + 6 + rowH * i + rowH / 2;
        if (it.ring) {
            p.setPen(QPen(it.color, 1.5));
            p.setBrush(Qt::NoBrush);
        } else {
            p.setPen(Qt::NoPen);
            p.setBrush(it.color);
        }
        p.drawEllipse(QPointF(box.left() + 14, y), 3.5, 3.5);
        p.setPen(Theme::TextMuted);
        p.drawText(QRectF(box.left() + 26, y - rowH / 2, textWidth + 4, rowH), Qt::AlignVCenter | Qt::AlignLeft, it.text);
    }
}

void RoverMap::drawEmpty(QPainter &p) const
{
    p.setPen(Theme::TextMuted);
    p.setFont(Theme::font(13, QFont::Medium));
    p.drawText(rect().adjusted(0, 0, 0, -20), Qt::AlignCenter, tr("Waiting for rover telemetry"));
    p.setPen(Theme::TextFaint);
    p.setFont(Theme::font(12));
    p.drawText(rect().adjusted(0, 40, 0, 0), Qt::AlignCenter,
               tr("Start the simulator: ./build/release/app/rover_sim --wds 127.0.0.1:8080"));
}

void RoverMap::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setClipRect(rect());
    if (!m_hasHello) {
        drawEmpty(p);
        return;
    }

    const QTransform t = worldToScreen();
    const double scale = t.m11();
    drawGrid(p, t);

    // Obstacles mapped so far
    const double cell = qMax(1.5, kCell * scale);
    p.setPen(Qt::NoPen);
    p.setBrush(withAlpha(Theme::Stopped, 0.35));
    for (const quint32 key : m_mapped) {
        const QPointF c = t.map(cellCentre(key));
        p.drawRect(QRectF(c.x() - cell / 2, c.y() - cell / 2, cell, cell));
    }

    // Trail
    if (m_trail.size() > 1) {
        p.setPen(QPen(withAlpha(Theme::Accent, 0.45), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPolyline(t.map(QPolygonF(m_trail)));
    }

    if (!m_hasFrame) {
        drawLegend(p);
        return;
    }
    const RoverTelemetry &f = m_frame;
    const QPointF fwd(qCos(f.heading), qSin(f.heading));
    const QPointF left(-fwd.y(), fwd.x());

    // Camera field of view
    if (m_hello.cameraRange > 0) {
        const QPointF eye = f.position + fwd * m_hello.lidarMount.x();
        QPainterPath wedge;
        wedge.moveTo(eye);
        const int steps = 24;
        for (int i = 0; i <= steps; ++i) {
            const double a = f.heading - m_hello.cameraFov / 2 + m_hello.cameraFov * i / steps;
            wedge.lineTo(eye + QPointF(qCos(a), qSin(a)) * m_hello.cameraRange);
        }
        wedge.closeSubpath();
        p.setPen(QPen(withAlpha(Theme::Accent, 0.25), 1, Qt::DashLine));
        p.setBrush(withAlpha(Theme::Accent, 0.05));
        p.drawPath(t.map(wedge));
    }

    // Current lidar scan
    if (!f.lidar.isEmpty()) {
        const QPointF origin = f.position + fwd * m_hello.lidarMount.x() + left * m_hello.lidarMount.y();
        const int rays = f.lidar.size();
        const double dot = qMax(2.0, 0.06 * scale);
        p.setPen(Qt::NoPen);
        for (int i = 0; i < rays; ++i) {
            if (!f.lidar[i])
                continue;
            const QChar kind = f.lidarKind(i);
            p.setBrush(kind == 'b' ? Theme::TextMuted : kind == 's' ? Theme::SeriesY : Theme::Stopped);
            const double a = f.heading + 2 * M_PI * i / rays;
            p.drawEllipse(t.map(origin + QPointF(qCos(a), qSin(a)) * *f.lidar[i]), dot / 2, dot / 2);
        }
    }

    // Planned route
    if (f.route.size() > 1) {
        QPolygonF route = t.map(QPolygonF(f.route));
        p.setPen(QPen(Theme::Accent, 1.5, Qt::DashLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPolyline(route);
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Accent);
        for (const QPointF &pt : route)
            p.drawEllipse(pt, 2.5, 2.5);
    }

    // Samples recognised so far
    p.setFont(Theme::font(11, QFont::Medium));
    QSet<QString> visible;
    for (const RoverSample &s : f.samples)
        visible.insert(s.name);
    for (const KnownSample &k : std::as_const(m_samples)) {
        const RoverSample &s = k.sample;
        const QPointF c = t.map(s.position);
        const double r = qMax(3.0, s.radius * scale);
        if (k.collected) {
            p.setPen(QPen(Theme::TextFaint, 1.2));
            p.setBrush(Qt::NoBrush);
            p.drawEllipse(c, r, r);
            p.drawLine(c + QPointF(-r * 0.6, -r * 0.6), c + QPointF(r * 0.6, r * 0.6));
            p.drawLine(c + QPointF(-r * 0.6, r * 0.6), c + QPointF(r * 0.6, -r * 0.6));
            continue;
        }
        const QColor color = s.inReach ? Theme::Ok : s.driveOver ? Theme::TextMuted : Theme::SeriesY;
        const bool seenNow = visible.contains(s.name);
        p.setPen(QPen(color, seenNow ? 2.0 : 1.2));
        p.setBrush(withAlpha(color, seenNow ? 0.22 : 0.08));
        p.drawEllipse(c, r, r);
        if (s.name == f.target) {
            p.setPen(QPen(Theme::Accent, 1.5));
            p.setBrush(Qt::NoBrush);
            p.drawEllipse(c, r + 5, r + 5);
        }
        p.setPen(seenNow ? Theme::Text : Theme::TextMuted);
        p.drawText(c + QPointF(r + 4, 4), s.name);
    }

    // Rovers
    for (const RoverBody &b : f.rovers) {
        const bool self = b.name == f.rover;
        const QPolygonF body = t.map(footprint(b.position, b.heading, b.length, b.width));
        if (self) {
            p.setPen(QPen(Theme::Text, 1.2));
            p.setBrush(withAlpha(Theme::Accent, 0.85));
        } else {
            p.setPen(QPen(Theme::TextMuted, 1.5));
            p.setBrush(withAlpha(Theme::PanelRaised, 0.9));
        }
        p.drawPolygon(body);
        // heading arrow
        const QPointF bf(qCos(b.heading), qSin(b.heading));
        const QPointF bl(-bf.y(), bf.x());
        QPolygonF arrow({b.position + bf * (b.length * 0.42), b.position + bf * (b.length * 0.05) + bl * (b.width * 0.25),
                         b.position + bf * (b.length * 0.05) - bl * (b.width * 0.25)});
        p.setPen(Qt::NoPen);
        p.setBrush(self ? Theme::Text : Theme::TextMuted);
        p.drawPolygon(t.map(arrow));
        p.setPen(self ? Theme::Text : Theme::TextMuted);
        p.setFont(Theme::font(11, self ? QFont::DemiBold : QFont::Normal));
        const QRectF br = body.boundingRect();
        p.drawText(QPointF(br.right() + 6, br.top() + 2), b.name);
    }

    drawLegend(p);
}

void RoverMap::wheelEvent(QWheelEvent *event)
{
    const double factor = qPow(1.0015, event->angleDelta().y());
    const double zoom = qBound(0.5, m_zoom * factor, 20.0);
    // Keep the point under the cursor fixed.
    const QRectF area = QRectF(rect()).adjusted(16, 16, -16, -30);
    const QPointF anchor = event->position() - area.center() - m_pan;
    m_pan -= anchor * (zoom / m_zoom - 1.0);
    m_zoom = zoom;
    update();
}

void RoverMap::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragFrom = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

void RoverMap::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_dragging)
        return;
    m_pan += event->pos() - m_dragFrom;
    m_dragFrom = event->pos();
    update();
}

void RoverMap::mouseReleaseEvent(QMouseEvent *)
{
    m_dragging = false;
    setCursor(Qt::OpenHandCursor);
}

void RoverMap::mouseDoubleClickEvent(QMouseEvent *)
{
    m_zoom = 1.0;
    m_pan = {};
    update();
}
