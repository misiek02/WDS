#include "speedometer.hh"
#include "theme.hh"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {
constexpr double kStart = 225.0;   // degrees, Qt convention (0 = 3 o'clock, counter-clockwise)
constexpr double kSpan = 270.0;
}

Speedometer::Speedometer(QWidget *parent)
    : QWidget(parent), m_speed(0), m_shown(0)
{
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &Speedometer::updateNeedle);
    m_timer->start(16);
    setMinimumSize(220, 190);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void Speedometer::setSpeed(int speed)
{
    m_speed = qBound(0.0, double(speed), m_max);
}

void Speedometer::setScale(double max, double tickStep, double labelStep, const QString &unit, int decimals)
{
    m_max = max;
    m_tickStep = tickStep;
    m_labelStep = labelStep;
    m_unit = unit;
    m_decimals = decimals;
    m_speed = qBound(-m_max, m_speed, m_max);
    update();
}

void Speedometer::setSpeedValue(float value)
{
    // Fractional scales (m/s) keep the decimals and the sign (reversing); the classic one is whole mm/s.
    if (m_decimals > 0)
        m_speed = qBound(-m_max, double(value), m_max);
    else
        setSpeed(static_cast<int>(value));
}

void Speedometer::updateNeedle()
{
    const double diff = m_speed - m_shown;
    if (qAbs(diff) < m_max * 0.0005) {
        if (m_shown != m_speed) { m_shown = m_speed; update(); }
        return;
    }
    m_shown += diff * 0.2;
    update();
}

void Speedometer::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Fit a 270-degree dial: its height is about 0.85 of its width.
    // Labels sit outside the arc, so the dial keeps a margin for them.
    const double side = qMin<double>(width(), height() / 0.86);
    const double r = side * 0.37;
    const QPointF c(width() / 2.0, (height() - side * 0.86) / 2.0 + side * 0.48);
    const double stroke = qMax(6.0, r * 0.09);
    const QRectF arc(c.x() - r, c.y() - r, 2 * r, 2 * r);

    // Track
    QPen track(Theme::Track, stroke, Qt::SolidLine, Qt::RoundCap);
    p.setPen(track);
    p.drawArc(arc, int(kStart * 16), int(-kSpan * 16));

    // Value
    const double frac = qMin(qAbs(m_shown) / m_max, 1.0);
    if (frac > 0.002) {
        QPen value(Theme::Accent, stroke, Qt::SolidLine, Qt::RoundCap);
        p.setPen(value);
        p.drawArc(arc, int(kStart * 16), int(-kSpan * frac * 16));
    }

    // Ticks and labels
    p.setFont(Theme::numberFont(qMax(11, int(r * 0.12)), QFont::Normal));
    const int ticks = qRound(m_max / m_tickStep);
    const int labelEvery = qMax(1, qRound(m_labelStep / m_tickStep));
    const int labelDecimals = m_labelStep < 1 ? 1 : 0;
    for (int k = 0; k <= ticks; ++k) {
        const double i = k * m_tickStep;
        const bool major = k % 2 == 0;
        const double a = qDegreesToRadians(kStart - kSpan * i / m_max);
        const double r1 = r - stroke * 0.5 - r * 0.05;
        const double r2 = r1 - (major ? r * 0.08 : r * 0.04);
        const QPointF dir(qCos(a), -qSin(a));
        p.setPen(QPen(major ? Theme::TextMuted : Theme::TextFaint, major ? 1.5 : 1.0));
        p.drawLine(c + dir * r1, c + dir * r2);
        if (k % labelEvery == 0) {
            const QPointF at = c + dir * (r + stroke * 0.5 + r * 0.17);
            p.setPen(Theme::TextMuted);
            p.drawText(QRectF(at.x() - 20, at.y() - 10, 40, 20), Qt::AlignCenter, QString::number(i, 'f', labelDecimals));
        }
    }

    // Needle
    const double na = qDegreesToRadians(kStart - kSpan * frac);
    const QPointF ndir(qCos(na), -qSin(na));
    const QPointF nperp(-ndir.y(), ndir.x());
    const double nlen = r - stroke * 0.5 - r * 0.2;
    QPainterPath needle;
    needle.moveTo(c + ndir * nlen);
    needle.lineTo(c + nperp * (r * 0.025));
    needle.lineTo(c - nperp * (r * 0.025));
    needle.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(Theme::Text);
    p.drawPath(needle);
    p.setBrush(Theme::Panel);
    p.setPen(QPen(Theme::Text, 2));
    p.drawEllipse(c, r * 0.045, r * 0.045);

    // Readout
    p.setPen(Theme::Text);
    p.setFont(Theme::numberFont(qMax(22, int(r * 0.4)), QFont::DemiBold));
    const QRectF num(c.x() - r, c.y() + r * 0.28, 2 * r, r * 0.46);
    p.drawText(num, Qt::AlignHCenter | Qt::AlignBottom, m_decimals > 0 ? QString::number(m_shown, 'f', m_decimals) : QString::number(qRound(m_shown)));
    p.setPen(Theme::TextMuted);
    p.setFont(Theme::font(qMax(11, int(r * 0.11))));
    p.drawText(QRectF(c.x() - r, num.bottom() + 2, 2 * r, r * 0.16), Qt::AlignHCenter | Qt::AlignTop, m_unit);
}
