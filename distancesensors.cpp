#include "distancesensors.hh"
#include "theme.hh"

#include <QGridLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>

namespace {
constexpr int kFrontMin = 4, kFrontMax = 30;    // Sharp range [cm]
constexpr int kSideMin = 2, kSideMax = 200;     // ToF range [cm]

double fraction(int v, int lo, int hi)
{
    return qBound(0.0, double(v - lo) / (hi - lo), 1.0);
}

QLabel *statValue(QWidget *parent)
{
    auto *l = new QLabel("0.00", parent);
    l->setFont(Theme::numberFont(22, QFont::DemiBold));
    l->setStyleSheet(QString("color:%1").arg(Theme::Text.name()));
    return l;
}

QLabel *statCaption(const QString &text, QWidget *parent)
{
    auto *l = new QLabel(text, parent);
    l->setFont(Theme::font(12));
    l->setStyleSheet(QString("color:%1").arg(Theme::TextMuted.name()));
    return l;
}
}

DistanceSensors::DistanceSensors(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(280, 200);

    m_pose = new QWidget(parent);
    auto *grid = new QGridLayout(m_pose);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(24);
    grid->setVerticalSpacing(2);
    m_x = statValue(m_pose);
    m_y = statValue(m_pose);
    m_angle = statValue(m_pose);
    grid->addWidget(statCaption(tr("X position [m]"), m_pose), 0, 0);
    grid->addWidget(statCaption(tr("Y position [m]"), m_pose), 0, 1);
    grid->addWidget(statCaption(tr("Angle [rad]"), m_pose), 0, 2);
    grid->addWidget(m_x, 1, 0);
    grid->addWidget(m_y, 1, 1);
    grid->addWidget(m_angle, 1, 2);
    for (int c = 0; c < 3; ++c)
        grid->setColumnStretch(c, 1);
}

DistanceSensors::~DistanceSensors() = default;

void DistanceSensors::setSharpValue(int value) { m_front = value; update(); }
void DistanceSensors::setTof1Value(int value)  { m_left = value;  update(); }
void DistanceSensors::setTof2Value(int value)  { m_right = value; update(); }

void DistanceSensors::setXValue(float value)     { m_x->setText(QString::number(value, 'f', 2)); }
void DistanceSensors::setYValue(float value)     { m_y->setText(QString::number(value, 'f', 2)); }
void DistanceSensors::setAngleValue(float value) { m_angle->setText(QString::number(value, 'f', 2)); }

void DistanceSensors::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QRectF area = rect().adjusted(4, 4, -4, -4);
    const QPointF c = area.center() + QPointF(0, area.height() * 0.16);

    // Robot body, top view
    const double bw = qMin(area.width() * 0.16, area.height() * 0.30);
    const double bh = bw * 1.25;
    const QRectF body(c.x() - bw / 2, c.y() - bh / 2, bw, bh);
    p.setPen(QPen(Theme::TextMuted, 1.5));
    p.setBrush(Theme::PanelRaised);
    p.drawRoundedRect(body, bw * 0.18, bw * 0.18);
    // heading marker
    QPainterPath arrow;
    arrow.moveTo(c.x(), body.top() + bh * 0.22);
    arrow.lineTo(c.x() + bw * 0.16, body.top() + bh * 0.42);
    arrow.lineTo(c.x() - bw * 0.16, body.top() + bh * 0.42);
    arrow.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(Theme::TextMuted);
    p.drawPath(arrow);

    const double thick = qMax(8.0, bw * 0.16);
    const double gap = 10;

    auto drawBar = [&](const QRectF &track, double frac, Qt::Edge from) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Track);
        p.drawRoundedRect(track, thick / 2, thick / 2);
        QRectF fill = track;
        switch (from) {
        case Qt::BottomEdge: fill.setTop(track.bottom() - track.height() * frac); break;
        case Qt::RightEdge:  fill.setLeft(track.right() - track.width() * frac); break;
        case Qt::LeftEdge:   fill.setRight(track.left() + track.width() * frac); break;
        default: break;
        }
        if (frac > 0.001) {
            p.setBrush(Theme::Accent);
            p.drawRoundedRect(fill, thick / 2, thick / 2);
        }
    };

    auto drawReading = [&](const QRectF &box, int value, const QString &name, Qt::Alignment align) {
        p.setPen(Theme::Text);
        p.setFont(Theme::numberFont(20, QFont::DemiBold));
        const QString num = QString::number(value);
        const QFontMetricsF fm(p.font());
        QRectF numBox = box;
        numBox.setHeight(fm.height());
        p.drawText(numBox, align | Qt::AlignTop, num + " ");
        // unit + name on the second line
        p.setPen(Theme::TextMuted);
        p.setFont(Theme::font(12));
        QRectF cap = box;
        cap.setTop(numBox.bottom());
        p.drawText(cap, align | Qt::AlignTop, name + "  ·  cm");
    };

    // Front: vertical bar above the robot, growing from the robot outwards = farther away
    const double frontLen = qMax(30.0, body.top() - area.top() - gap - 4);
    const QRectF frontTrack(c.x() - thick / 2, body.top() - gap - frontLen, thick, frontLen);
    drawBar(frontTrack, fraction(m_front, kFrontMin, kFrontMax), Qt::BottomEdge);
    drawReading(QRectF(frontTrack.right() + 14, frontTrack.top(), area.width() / 2 - thick, 50),
                m_front, tr("Front"), Qt::AlignLeft);

    // Left / right: horizontal bars
    const double sideLen = qMax(40.0, body.left() - area.left() - gap);
    const QRectF leftTrack(body.left() - gap - sideLen, c.y() - thick / 2, sideLen, thick);
    const QRectF rightTrack(body.right() + gap, c.y() - thick / 2, sideLen, thick);
    drawBar(leftTrack, fraction(m_left, kSideMin, kSideMax), Qt::RightEdge);
    drawBar(rightTrack, fraction(m_right, kSideMin, kSideMax), Qt::LeftEdge);
    drawReading(QRectF(leftTrack.left(), leftTrack.top() - 50, sideLen, 46), m_left, tr("Left"), Qt::AlignLeft);
    drawReading(QRectF(rightTrack.left(), rightTrack.top() - 50, sideLen, 46), m_right, tr("Right"), Qt::AlignRight);

    // range hints at the far end of every bar
    p.setPen(Theme::TextMuted);
    p.setFont(Theme::numberFont(11, QFont::Normal));
    p.drawText(QRectF(leftTrack.left(), leftTrack.bottom() + 4, sideLen, 16), Qt::AlignLeft, QString::number(kSideMax));
    p.drawText(QRectF(rightTrack.left(), rightTrack.bottom() + 4, sideLen, 16), Qt::AlignRight, QString::number(kSideMax));
    p.drawText(QRectF(frontTrack.left() - 44, frontTrack.top() - 2, 36, 16), Qt::AlignRight | Qt::AlignTop, QString::number(kFrontMax));
}
