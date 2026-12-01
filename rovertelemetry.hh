#ifndef ROVERTELEMETRY_HH
#define ROVERTELEMETRY_HH

#include <QJsonObject>
#include <QMetaType>
#include <QPointF>
#include <QString>
#include <QStringList>
#include <QVector>
#include <optional>

/**
 * @file rovertelemetry.hh
 * @brief Messages sent by the Mars rover simulator (../Rover) over the TCP link.
 *
 * The simulator connects to the ground station and sends newline-delimited JSON:
 * a "hello" message (world, rover geometry, sensor layout) and "telemetry" messages
 * (~20 per second). Lengths are metres, angles radians (counter-clockwise, 0 = world +X),
 * speeds m/s and rad/s, acceleration g.
 */

/** @brief One time-of-flight range finder fixed to the rover body. */
struct RoverTofSpec {
    QString name;
    QPointF mount;      ///< rover frame, X forward, Y left [m]
    double angle = 0;   ///< relative to the heading [rad]
    double range = 0;   ///< maximum range [m]
    double fov = 0;     ///< cone angle [rad]
};

/** @brief Static description of the connected rover, from the "hello" message. */
struct RoverHello {
    QString source;
    QPointF worldMin, worldMax;
    QString name;
    double length = 0, width = 0, height = 0, trackGap = 0, clearance = 0;
    double maxSpeed = 0, turnRate = 0, reach = 0;
    bool collector = false;
    QVector<RoverTofSpec> tof;
    int lidarRays = 0;
    double lidarRange = 0;
    QPointF lidarMount;
    double cameraRange = 0, cameraFov = 0;

    static RoverHello fromJson(const QJsonObject &o);
};

/** @brief One object the lidar sees, at its closest point. */
struct RoverObstacle {
    QString kind;       ///< "sample", "rover" or "boundary"
    QString name;
    double distance = 0;
    double bearing = 0; ///< relative to the heading [rad]
    QPointF position;   ///< world [m]
    bool blocking = true;
};

/** @brief A sample recognised by the rover's camera. */
struct RoverSample {
    QString name;
    QPointF position;
    double radius = 0, height = 0, distance = 0, bearing = 0;
    bool driveOver = false;
    bool inReach = false;
};

/** @brief Another rover in the world (fleet positions). */
struct RoverBody {
    QString name;
    QPointF position;
    double heading = 0, length = 0, width = 0;
};

struct RoverLogLine {
    bool warning = false;
    QString text;
};

/** @brief One "telemetry" message. */
struct RoverTelemetry {
    double time = 0;
    QString rover;
    int index = 0;
    QPointF position;
    double heading = 0;
    double speed = 0, angularSpeed = 0, accelX = 0, accelY = 0;
    QString mode;       ///< "auto", "queued", "moving" or "idle"
    QString target;     ///< sample the autopilot is heading for (may be empty)
    QVector<QPointF> route;
    QStringList cargo;
    int samplesLeft = 0;
    QVector<std::optional<double>> tof;
    QVector<std::optional<double>> lidar;
    QString lidarKinds; ///< one char per ray: s sample, r rover, b boundary, - nothing
    QVector<RoverObstacle> obstacles;
    QVector<RoverSample> samples;
    QVector<RoverBody> rovers;
    QVector<RoverLogLine> log;

    /** @brief What lidar ray @p i hit ('-' when nothing or unknown). */
    QChar lidarKind(int i) const { return i >= 0 && i < lidarKinds.size() ? lidarKinds.at(i) : QChar('-'); }

    static RoverTelemetry fromJson(const QJsonObject &o);
};

Q_DECLARE_METATYPE(RoverHello)
Q_DECLARE_METATYPE(RoverTelemetry)

#endif // ROVERTELEMETRY_HH
