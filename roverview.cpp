#include "roverview.hh"
#include "accelerationchart.hh"
#include "panel.hh"
#include "proximityview.hh"
#include "rovermap.hh"
#include "speedometer.hh"
#include "theme.hh"

#include <QChartView>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QtMath>

namespace {

QString metres(double v) { return QString::number(v, 'f', 2); }
QString degrees(double rad) { return QString::number(qRadiansToDegrees(rad), 'f', 0) + "°"; }

QLabel *caption(const QString &text, QWidget *parent)
{
    auto *l = new QLabel(text, parent);
    l->setFont(Theme::font(12));
    l->setStyleSheet(QString("color:%1").arg(Theme::TextMuted.name()));
    return l;
}

}

RoverView::RoverView(QWidget *parent)
    : QWidget(parent)
{
    auto *content = new QHBoxLayout(this);
    content->setContentsMargins(12, 12, 12, 12);
    content->setSpacing(12);

    auto *left = new QVBoxLayout();
    left->setSpacing(12);
    auto *right = new QVBoxLayout();
    right->setSpacing(12);

    // ---- Map ---------------------------------------------------------------
    m_map = new RoverMap(this);
    auto *mapPanel = new Panel(tr("World map"), this);
    mapPanel->setMeta(tr("drag to pan · scroll to zoom · double-click to fit"));
    mapPanel->addBody(m_map, 1);

    // ---- Detections ----------------------------------------------------------
    m_detections = new QTreeWidget(this);
    m_detections->setObjectName("Detections");
    m_detections->setColumnCount(4);
    m_detections->setHeaderLabels({tr("Object"), tr("Status"), tr("Distance"), tr("Bearing")});
    m_detections->setRootIsDecorated(false);
    m_detections->setIndentation(0);
    m_detections->setUniformRowHeights(true);
    m_detections->setSelectionMode(QAbstractItemView::NoSelection);
    m_detections->setFocusPolicy(Qt::NoFocus);
    m_detections->header()->setStretchLastSection(false);
    m_detections->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_detections->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_detections->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_detections->header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_obstacleGroup = new QTreeWidgetItem(m_detections, {tr("Obstacles")});
    m_sampleGroup = new QTreeWidgetItem(m_detections, {tr("Samples")});
    for (QTreeWidgetItem *group : {m_obstacleGroup, m_sampleGroup}) {
        group->setFirstColumnSpanned(true);
        group->setFont(0, Theme::font(12, QFont::DemiBold));
        group->setForeground(0, Theme::TextMuted);
        group->setExpanded(true);
    }
    m_detectionsPanel = new Panel(tr("Detections"), this);
    m_detectionsPanel->setMeta(tr("lidar obstacles · camera samples"));
    m_detectionsPanel->addBody(m_detections, 1);

    // ---- Log and commands ----------------------------------------------------
    m_log = new QPlainTextEdit(this);
    m_log->setObjectName("Log");
    m_log->setReadOnly(true);
    m_log->setMaximumBlockCount(500);
    m_log->setFont(Theme::numberFont(12, QFont::Normal));

    auto *buttons = new QHBoxLayout();
    buttons->setSpacing(8);
    m_autoButton = new QPushButton(tr("Autopilot"), this);
    m_autoButton->setObjectName("Primary");
    auto *stop = new QPushButton(tr("Stop"), this);
    auto *pick = new QPushButton(tr("Pick up"), this);
    auto *next = new QPushButton(tr("Next rover"), this);
    for (QPushButton *b : {m_autoButton, stop, pick, next}) {
        b->setCursor(Qt::PointingHandCursor);
        buttons->addWidget(b);
        m_commandButtons << b;
    }
    buttons->addStretch(1);
    connect(m_autoButton, &QPushButton::clicked, this, [this]() { send(m_autonomous ? "stop" : "auto"); });
    connect(stop, &QPushButton::clicked, this, [this]() { send("stop"); });
    connect(pick, &QPushButton::clicked, this, [this]() { send("pick"); });
    connect(next, &QPushButton::clicked, this, [this]() {
        send(QString("select %1").arg((m_roverIndex + 1) % qMax(1, m_roverCount) + 1));
    });

    m_command = new QLineEdit(this);
    m_command->setPlaceholderText(tr("Command, e.g. drive 20 · turn -90 · list · help   (Enter to send)"));
    m_command->installEventFilter(this);
    connect(m_command, &QLineEdit::returnPressed, this, [this]() {
        const QString line = m_command->text().trimmed();
        if (line.isEmpty())
            return;
        send(line);
        m_history.removeAll(line);
        m_history << line;
        m_historyAt = m_history.size();
        m_command->clear();
    });

    m_logBody = new QWidget(this);
    auto *logLayout = new QVBoxLayout(m_logBody);
    logLayout->setContentsMargins(0, 0, 0, 0);
    logLayout->setSpacing(10);
    logLayout->addWidget(m_log, 1);
    logLayout->addLayout(buttons);
    logLayout->addWidget(m_command);
    m_logPanel = new Panel(tr("Rover log"), this);
    m_logPanel->setMeta(tr("commands go to the simulator"));
    m_logPanel->addBody(m_logBody, 1);

    // Narrow windows: detections and log share one panel as tabs (see resizeEvent).
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName("PanelTabs");
    m_tabs->setDocumentMode(true);
    m_tabsPanel = new Panel(tr("Activity"), this);
    m_tabsPanel->addBody(m_tabs, 1);
    m_tabsPanel->hide();

    auto *bottom = new QHBoxLayout();
    bottom->setSpacing(12);
    bottom->addWidget(m_detectionsPanel, 1);
    bottom->addWidget(m_logPanel, 1);
    bottom->addWidget(m_tabsPanel, 1);

    left->addWidget(mapPanel, 3);
    left->addLayout(bottom, 2);

    // ---- Motion ---------------------------------------------------------------
    m_speed = new Speedometer(this);
    m_speed->setScale(2.5, 0.125, 0.5, "m/s", 2);
    m_statsBox = new QWidget(this);
    auto *grid = new QGridLayout(m_statsBox);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(20);
    grid->setVerticalSpacing(2);
    m_mode = addStat(tr("Mode"), 0, 0);
    m_target = addStat(tr("Target"), 0, 1);
    m_heading = addStat(tr("Heading"), 2, 0);
    m_turn = addStat(tr("Turn rate [°/s]"), 2, 1);
    m_x = addStat(tr("X [m]"), 4, 0);
    m_y = addStat(tr("Y [m]"), 4, 1);
    m_cargo = addStat(tr("Cargo"), 6, 0);
    m_left = addStat(tr("Samples left"), 6, 1);
    grid->setRowStretch(8, 1);

    m_motionPanel = new Panel(tr("Motion"), this);
    auto *motion = new QHBoxLayout();
    motion->setSpacing(12);
    motion->addWidget(m_speed, 3);
    motion->addWidget(m_statsBox, 2);
    m_motionPanel->body()->addLayout(motion, 1);

    // ---- Proximity --------------------------------------------------------
    m_proximity = new ProximityView(this);
    m_proximityPanel = new Panel(tr("Lidar and ToF sensors"), this);
    m_proximityPanel->addBody(m_proximity, 1);

    // ---- Acceleration --------------------------------------------------------
    m_accel = new AccelerationChart();
    m_accel->setParent(this);
    QChartView *chartView = m_accel->getChartView();
    chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    chartView->setMinimumHeight(150);
    auto *chartPanel = new Panel(tr("Acceleration"), this);
    chartPanel->setMeta(tr("X along heading · Y lateral · last 10 s · g"));
    chartPanel->addBody(chartView, 1);

    right->addWidget(m_motionPanel, 3);
    right->addWidget(m_proximityPanel, 4);
    right->addWidget(chartPanel, 2);

    content->addLayout(left, 3);
    content->addLayout(right, 2);

    setConnected(false);
    m_detectionsClock.start();
}

QLabel *RoverView::addStat(const QString &text, int row, int column)
{
    auto *grid = static_cast<QGridLayout *>(m_statsBox->layout());
    grid->addWidget(caption(text, m_statsBox), row, column);
    auto *value = new QLabel("–", m_statsBox);
    value->setFont(Theme::numberFont(16, QFont::DemiBold));
    value->setStyleSheet(QString("color:%1").arg(Theme::Text.name()));
    value->setMinimumWidth(70);
    grid->addWidget(value, row + 1, column);
    return value;
}

void RoverView::send(const QString &line)
{
    // No local echo: the simulator logs "> command" when it runs it, which confirms delivery.
    emit commandRequested(line);
}

void RoverView::setConnected(bool connected)
{
    for (QPushButton *b : std::as_const(m_commandButtons))
        b->setEnabled(connected);
    m_command->setEnabled(connected);
}

void RoverView::setHello(const RoverHello &hello)
{
    m_hello = hello;
    m_map->setHello(hello);
    m_proximity->setHello(hello);
    // Full scale a bit above the top speed, rounded to 0.5 m/s.
    const double max = qMax(0.5, qCeil(hello.maxSpeed * 1.2 / 0.5) * 0.5);
    m_speed->setScale(max, max <= 2.0 ? 0.125 : 0.25, max <= 2.0 ? 0.5 : 1.0, "m/s", 2);
    m_motionPanel->setMeta(tr("%1 · top speed %2 m/s").arg(hello.name).arg(hello.maxSpeed, 0, 'f', 1));
    m_proximityPanel->setMeta(tr("lidar %1 rays · %2 m  ·  %3 ToF")
                                  .arg(hello.lidarRays)
                                  .arg(hello.lidarRange, 0, 'g', 3)
                                  .arg(hello.tof.size()));
    m_log->appendHtml(QString("<span style='color:%1'>%2</span>")
                          .arg(Theme::TextMuted.name(),
                               tr("Connected: %1, rover %2 (%3)")
                                   .arg(hello.source, hello.name,
                                        hello.collector ? tr("sample collector") : tr("scout"))
                                   .toHtmlEscaped()));
}

void RoverView::setTelemetry(const RoverTelemetry &f)
{
    m_roverIndex = f.index;
    m_roverCount = qMax(1, int(f.rovers.size()));
    m_autonomous = f.mode == "auto";
    m_autoButton->setText(m_autonomous ? tr("Stop autopilot") : tr("Autopilot"));

    m_map->setTelemetry(f);
    m_proximity->setTelemetry(f);
    m_speed->setSpeedValue(float(f.speed));
    m_accel->setXValue(float(f.accelX));
    m_accel->setYValue(float(f.accelY));

    const QHash<QString, QString> modes{
        {"auto", tr("Auto")}, {"queued", tr("Command")}, {"moving", tr("Manual")}, {"idle", tr("Idle")}};
    m_mode->setText(modes.value(f.mode, f.mode));
    m_mode->setStyleSheet(QString("color:%1").arg((f.mode == "idle" ? Theme::TextMuted : f.mode == "auto" ? Theme::Ok : Theme::Text).name()));
    m_target->setText(f.target.isEmpty() ? "–" : f.target);
    m_heading->setText(degrees(f.heading));
    m_turn->setText(QString::number(qRadiansToDegrees(f.angularSpeed), 'f', 0));
    m_x->setText(metres(f.position.x()));
    m_y->setText(metres(f.position.y()));
    m_cargo->setText(QString::number(f.cargo.size()));
    m_left->setText(QString::number(f.samplesLeft));

    for (const RoverLogLine &line : f.log) {
        const QColor color = line.warning ? Theme::SeriesY : line.text.startsWith("> ") ? Theme::Accent : Theme::Text;
        m_log->appendHtml(QString("<span style='color:%1'>%2</span>").arg(color.name(), line.text.toHtmlEscaped()));
    }

    // The table is read, not watched: 4 updates per second keep it legible.
    if (m_detectionsClock.elapsed() > 250) {
        m_detectionsClock.restart();
        updateDetections(f);
    }
}

void RoverView::updateDetections(const RoverTelemetry &f)
{
    auto fill = [](QTreeWidgetItem *group, int count, auto &&make) {
        while (group->childCount() > count)
            delete group->takeChild(group->childCount() - 1);
        while (group->childCount() < count)
            new QTreeWidgetItem(group);
        for (int i = 0; i < count; ++i) {
            QTreeWidgetItem *item = group->child(i);
            make(i, item);
            item->setTextAlignment(2, Qt::AlignRight | Qt::AlignVCenter);
            item->setTextAlignment(3, Qt::AlignRight | Qt::AlignVCenter);
            item->setFont(2, Theme::numberFont(12, QFont::Normal));
            item->setFont(3, Theme::numberFont(12, QFont::Normal));
        }
    };

    fill(m_obstacleGroup, f.obstacles.size(), [&](int i, QTreeWidgetItem *item) {
        const RoverObstacle &o = f.obstacles[i];
        item->setText(0, o.kind == "boundary" ? tr("World edge") : o.name);
        item->setText(1, o.kind == "boundary" ? tr("wall")
                         : o.kind == "rover"  ? tr("rover · blocking")
                         : o.blocking         ? tr("sample · blocking")
                                              : tr("sample · low"));
        item->setForeground(1, o.blocking ? Theme::SeriesY : Theme::TextMuted);
        item->setText(2, metres(o.distance) + " m");
        item->setText(3, degrees(o.bearing));
    });
    fill(m_sampleGroup, f.samples.size(), [&](int i, QTreeWidgetItem *item) {
        const RoverSample &s = f.samples[i];
        item->setText(0, s.name == f.target ? s.name + "  ◂ " + tr("target") : s.name);
        QString status = s.inReach ? tr("in reach") : s.driveOver ? tr("drive-over") : tr("blocking");
        status += QString(" · ⌀%1 m").arg(2 * s.radius, 0, 'f', 2);
        item->setText(1, status);
        item->setForeground(1, s.inReach ? Theme::Ok : s.driveOver ? Theme::TextMuted : Theme::SeriesY);
        item->setText(2, metres(s.distance) + " m");
        item->setText(3, degrees(s.bearing));
    });
    m_obstacleGroup->setText(0, tr("Obstacles  %1").arg(f.obstacles.size()));
    m_sampleGroup->setText(0, tr("Samples in view  %1").arg(f.samples.size()));
}

void RoverView::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const bool narrow = width() < 1280;
    if (narrow == m_narrow)
        return;
    m_narrow = narrow;
    if (narrow) {
        m_tabs->addTab(m_detections, tr("Detections"));
        m_tabs->addTab(m_logBody, tr("Rover log"));
        m_detectionsPanel->hide();
        m_logPanel->hide();
        m_tabsPanel->show();
    } else {
        m_tabs->clear();
        m_detectionsPanel->addBody(m_detections, 1);
        m_logPanel->addBody(m_logBody, 1);
        m_detections->show();
        m_logBody->show();
        m_tabsPanel->hide();
        m_detectionsPanel->show();
        m_logPanel->show();
    }
}

bool RoverView::eventFilter(QObject *watched, QEvent *event)
{
    // Up / Down walk through the command history.
    if (watched == m_command && event->type() == QEvent::KeyPress && !m_history.isEmpty()) {
        const int key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Up || key == Qt::Key_Down) {
            m_historyAt = qBound(0, m_historyAt + (key == Qt::Key_Up ? -1 : 1), int(m_history.size()));
            m_command->setText(m_historyAt < m_history.size() ? m_history[m_historyAt] : QString());
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}
