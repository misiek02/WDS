#include "canvas.hh"
#include "accelerationchart.hh"
#include "model3d.hh"
#include "panel.hh"
#include "roverview.hh"
#include "speedometer.hh"
#include "theme.hh"

#include <QChartView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QButtonGroup>
#include <QPushButton>
#include <QStackedWidget>
#include <QStyle>
#include <QVBoxLayout>
#include <QTimer>
#include <QVector3D>
#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QForwardRenderer>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QDirectionalLight>
#include <Qt3DRender/QPointLight>

namespace {

/** Small rounded status indicator: coloured dot + text. */
class StatusPill : public QWidget
{
public:
    explicit StatusPill(QWidget *parent = nullptr) : QWidget(parent)
    {
        setFont(Theme::font(13, QFont::Medium));
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }

    void setState(const QColor &color, const QString &text)
    {
        m_color = color;
        m_text = text;
        updateGeometry();
        update();
    }

    QSize sizeHint() const override
    {
        const QFontMetrics fm(font());
        return {fm.horizontalAdvance(m_text) + 40, 30};
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        QColor fill = m_color;
        fill.setAlphaF(0.12);
        QColor edge = m_color;
        edge.setAlphaF(0.35);
        p.setPen(QPen(edge, 1));
        p.setBrush(fill);
        p.drawRoundedRect(r, r.height() / 2, r.height() / 2);
        p.setPen(Qt::NoPen);
        p.setBrush(m_color);
        p.drawEllipse(QPointF(15, r.center().y()), 4, 4);
        p.setPen(Theme::Text);
        p.drawText(r.adjusted(27, 0, -12, 0), Qt::AlignVCenter | Qt::AlignLeft, m_text);
    }

private:
    QColor m_color = Theme::Stopped;
    QString m_text;
};

QWidget *buildModelView(QWidget *parent)
{
    auto *view = new Qt3DExtras::Qt3DWindow();
    view->defaultFrameGraph()->setClearColor(Theme::Panel);

    auto *container = QWidget::createWindowContainer(view, parent);
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    container->setMinimumSize(200, 160);

    auto *root = new Qt3DCore::QEntity();
    new Model3D(root);

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(35.0f, 16.0f / 9.0f, 1.0f, 5000.0f);
    camera->setPosition(QVector3D(210.0f, 150.0f, 250.0f));
    camera->setUpVector(QVector3D(0, 1, 0));
    camera->setViewCenter(QVector3D(0, 0, 0));

    auto *controller = new Qt3DExtras::QOrbitCameraController(root);
    controller->setCamera(camera);
    controller->setLinearSpeed(300.0f);
    controller->setLookSpeed(180.0f);

    // Key light from the camera side, soft fill from the opposite side.
    auto *key = new Qt3DCore::QEntity(root);
    auto *keyLight = new Qt3DRender::QDirectionalLight(key);
    keyLight->setWorldDirection(QVector3D(-0.6f, -0.8f, -0.5f));
    keyLight->setColor(Qt::white);
    keyLight->setIntensity(0.6f);
    key->addComponent(keyLight);

    auto *fill = new Qt3DCore::QEntity(root);
    auto *fillLight = new Qt3DRender::QDirectionalLight(fill);
    fillLight->setWorldDirection(QVector3D(0.7f, -0.2f, 0.6f));
    fillLight->setColor(QColor(0xc8, 0xc8, 0xc8));
    fillLight->setIntensity(0.22f);
    fill->addComponent(fillLight);

    view->setRootEntity(root);
    return container;
}

}

Canvas::Canvas(QWidget *parent)
    : QWidget{parent}
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    TcpServ *tcp = new TcpServ(this);
    tcp->hide();

    // ---- Top bar -------------------------------------------------------
    auto *topBar = new QWidget(this);
    topBar->setObjectName("TopBar");
    topBar->setAttribute(Qt::WA_StyledBackground, true);
    topBar->setFixedHeight(56);
    auto *top = new QHBoxLayout(topBar);
    top->setContentsMargins(20, 0, 16, 0);
    top->setSpacing(12);

    auto *name = new QLabel("KOTY", topBar);
    name->setObjectName("AppName");
    name->setFont(Theme::font(16, QFont::DemiBold));
    auto *meta = new QLabel(tr("Robot ground station · TCP port 8080"), topBar);
    meta->setObjectName("AppMeta");
    meta->setFont(Theme::font(13));
    meta->setMinimumWidth(0);
    meta->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);

    // Page switch: the KOTY robot dashboard or the Mars rover simulator.
    auto *pages = new QStackedWidget(this);
    auto *viewGroup = new QButtonGroup(topBar);
    auto *segments = new QWidget(topBar);
    segments->setObjectName("Segments");
    segments->setAttribute(Qt::WA_StyledBackground, true);
    segments->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto *segmentsLayout = new QHBoxLayout(segments);
    segmentsLayout->setContentsMargins(3, 3, 3, 3);
    segmentsLayout->setSpacing(2);
    const QString viewNames[] = {tr("Robot"), tr("Mars rover")};
    for (int i = 0; i < 2; ++i) {
        auto *segment = new QPushButton(viewNames[i], segments);
        segment->setObjectName("Segment");
        segment->setCheckable(true);
        segment->setChecked(i == 0);
        segment->setCursor(Qt::PointingHandCursor);
        viewGroup->addButton(segment, i);
        segmentsLayout->addWidget(segment);
    }
    connect(viewGroup, &QButtonGroup::idClicked, pages, &QStackedWidget::setCurrentIndex);

    auto *status = new StatusPill(topBar);
    auto *button = new QPushButton(topBar);
    button->setCursor(Qt::PointingHandCursor);
    button->setMinimumWidth(124);

    top->addWidget(name);
    top->addSpacing(4);
    top->addWidget(meta);
    top->addSpacing(12);
    top->addWidget(segments, 0, Qt::AlignVCenter);
    top->addStretch(1);
    m_topBarLayout = top;
    m_topBarInsertAt = top->count();
    top->addWidget(status);
    top->addWidget(button);
    mainLayout->addWidget(topBar);

    auto refresh = [tcp, status, button]() {
        if (tcp->listenFailed())
            status->setState(Theme::Stopped, tr("Port 8080 unavailable"));
        else if (tcp->hasClient())
            status->setState(Theme::Ok, tr("Robot connected"));
        else if (tcp->isActive())
            status->setState(Theme::Ok, tr("Server running"));
        else
            status->setState(Theme::Stopped, tr("Server stopped"));
        const bool active = tcp->isActive();
        button->setText(active ? tr("Stop server") : tr("Start server"));
        // While a robot is connected the toggle is secondary: no accent pulling at it.
        button->setObjectName(active ? "Danger" : (tcp->hasClient() ? "" : "Primary"));
        button->style()->unpolish(button);
        button->style()->polish(button);
    };
    refresh();
    m_refresh = refresh;
    m_status = status;

    connect(tcp, &TcpServ::clientsChanged, this, refresh);

    connect(button, &QPushButton::clicked, this, [tcp, refresh]() {
        if (tcp->isActive())
            tcp->deactivateServer();
        else
            tcp->activateServer();
        refresh();
    });

    // ---- Panels --------------------------------------------------------
    auto *robotPage = new QWidget(pages);
    auto *content = new QHBoxLayout(robotPage);
    content->setContentsMargins(12, 12, 12, 12);
    content->setSpacing(12);

    auto *left = new QVBoxLayout();
    left->setSpacing(12);
    auto *right = new QVBoxLayout();
    right->setSpacing(12);

    Speedometer *speed = new Speedometer(this);
    auto *speedPanel = new Panel(tr("Speed"), this);
    speedPanel->setMeta("0–100 mm/s");
    speedPanel->addBody(speed, 1);

    DistanceSensors *dist = new DistanceSensors(this);
    auto *posePanel = new Panel(tr("Position"), this);
    posePanel->addBody(dist->poseWidget());

    auto *distPanel = new Panel(tr("Distance sensors"), this);
    distPanel->setMeta(tr("front 4–30 · sides 2–200 cm"));
    distPanel->addBody(dist, 1);

    left->addWidget(speedPanel, 5);
    left->addWidget(posePanel, 0);
    left->addWidget(distPanel, 5);

    auto *modelPanel = new Panel(tr("Robot model"), this);
    modelPanel->setMeta(tr("drag to orbit · scroll to zoom"));
    modelPanel->addBody(buildModelView(modelPanel), 1);

    AccelerationChart *accelerationChart = new AccelerationChart();
    accelerationChart->setParent(this);
    QChartView *chartView = accelerationChart->getChartView();
    chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    chartView->setMinimumHeight(200);
    auto *chartPanel = new Panel(tr("Acceleration"), this);
    chartPanel->setMeta(tr("last 10 s · G"));
    chartPanel->addBody(chartView, 1);

    right->addWidget(modelPanel, 3);
    right->addWidget(chartPanel, 2);

    content->addLayout(left, 2);
    content->addLayout(right, 3);

    auto *roverView = new RoverView(pages);
    pages->addWidget(robotPage);
    pages->addWidget(roverView);
    mainLayout->addWidget(pages, 1);

    // ---- Mars rover simulator ------------------------------------------
    connect(tcp, &TcpServ::roverHello, roverView, &RoverView::setHello);
    connect(tcp, &TcpServ::roverTelemetry, roverView, &RoverView::setTelemetry);
    connect(roverView, &RoverView::commandRequested, tcp, &TcpServ::sendCommand);
    connect(tcp, &TcpServ::clientsChanged, roverView, [tcp, roverView]() { roverView->setConnected(tcp->hasClient()); });
    // When a rover simulator connects, show its page.
    connect(tcp, &TcpServ::roverHello, this, [pages, viewGroup, meta](const RoverHello &hello) {
        pages->setCurrentIndex(1);
        viewGroup->button(1)->setChecked(true);
        meta->setText(tr("Mars rover · %1").arg(hello.name));
    });
    connect(tcp, &TcpServ::clientsChanged, this, [tcp, meta]() {
        if (!tcp->hasClient())
            meta->setText(tr("Robot ground station · TCP port 8080"));
    });

    // ---- Data ----------------------------------------------------------
    connect(tcp, SIGNAL(valueSharpChanged(int)), dist, SLOT(setSharpValue(int)));
    connect(tcp, SIGNAL(valueTof1Changed(int)), dist, SLOT(setTof1Value(int)));
    connect(tcp, SIGNAL(valueTof2Changed(int)), dist, SLOT(setTof2Value(int)));
    connect(tcp, SIGNAL(valueXChanged(float)), dist, SLOT(setXValue(float)));
    connect(tcp, SIGNAL(valueYChanged(float)), dist, SLOT(setYValue(float)));
    connect(tcp, SIGNAL(valueAngleChanged(float)), dist, SLOT(setAngleValue(float)));
    connect(tcp, SIGNAL(valueSpeedChanged(float)), speed, SLOT(setSpeedValue(float)));
    connect(tcp, SIGNAL(accelerationXChanged(float)), accelerationChart, SLOT(setXValue(float)));
    connect(tcp, SIGNAL(accelerationYChanged(float)), accelerationChart, SLOT(setYValue(float)));
}

void Canvas::showNotice(const QString &text)
{
    static_cast<StatusPill *>(m_status)->setState(Theme::Stopped, text);
    QTimer::singleShot(5000, this, [this]() { m_refresh(); });
}

void Canvas::addTopBarWidget(QWidget *widget)
{
    m_topBarLayout->insertWidget(m_topBarInsertAt++, widget);
}
