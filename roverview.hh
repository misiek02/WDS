#ifndef ROVERVIEW_HH
#define ROVERVIEW_HH

#include "rovertelemetry.hh"

#include <QElapsedTimer>
#include <QWidget>

class AccelerationChart;
class Panel;
class ProximityView;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QTabWidget;
class QTreeWidget;
class QTreeWidgetItem;
class RoverMap;
class Speedometer;

/**
 * @file roverview.hh
 * @brief Dashboard page for the Mars rover simulator
 */

/**
 * @brief Dashboard page for the Mars rover simulator: world map, motion, lidar and ToF,
 * detections, acceleration, the rover's event log and a command line.
 */
class RoverView : public QWidget
{
    Q_OBJECT
public:
    explicit RoverView(QWidget *parent = nullptr);

public slots:
    void setHello(const RoverHello &hello);
    void setTelemetry(const RoverTelemetry &frame);
    /** @brief Enables the command controls while a robot is connected. */
    void setConnected(bool connected);

signals:
    /** @brief The operator issued a console command for the rover. */
    void commandRequested(const QString &line);

private:
    void send(const QString &line);
    void updateDetections(const RoverTelemetry &frame);
    QLabel *addStat(const QString &caption, int row, int column);

    RoverMap *m_map;
    Speedometer *m_speed;
    ProximityView *m_proximity;
    AccelerationChart *m_accel;
    QTreeWidget *m_detections;
    QTreeWidgetItem *m_obstacleGroup;
    QTreeWidgetItem *m_sampleGroup;
    QPlainTextEdit *m_log;
    QLineEdit *m_command;
    QList<QPushButton *> m_commandButtons;
    QPushButton *m_autoButton;
    Panel *m_motionPanel;
    Panel *m_proximityPanel;
    QWidget *m_statsBox;
    Panel *m_detectionsPanel;
    Panel *m_logPanel;
    Panel *m_tabsPanel;
    QWidget *m_logBody;
    QTabWidget *m_tabs;
    bool m_narrow = false;

    QLabel *m_mode, *m_target, *m_heading, *m_turn, *m_x, *m_y, *m_cargo, *m_left;

    RoverHello m_hello;
    int m_roverIndex = 0;
    int m_roverCount = 1;
    bool m_autonomous = false;
    QElapsedTimer m_detectionsClock;
    QStringList m_history;
    int m_historyAt = 0;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
};

#endif // ROVERVIEW_HH
