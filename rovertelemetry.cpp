#include "rovertelemetry.hh"

#include <QJsonArray>

namespace {

QPointF point(const QJsonValue &v)
{
    const QJsonArray a = v.toArray();
    return {a.at(0).toDouble(), a.at(1).toDouble()};
}

QPointF xy(const QJsonObject &o)
{
    return {o.value("x").toDouble(), o.value("y").toDouble()};
}

QVector<std::optional<double>> ranges(const QJsonValue &v)
{
    QVector<std::optional<double>> out;
    const QJsonArray a = v.toArray();
    out.reserve(a.size());
    for (const QJsonValue &item : a)
        out.append(item.isDouble() ? std::optional<double>(item.toDouble()) : std::nullopt);
    return out;
}

}

RoverHello RoverHello::fromJson(const QJsonObject &o)
{
    RoverHello h;
    h.source = o.value("source").toString();
    const QJsonObject world = o.value("world").toObject();
    h.worldMin = point(world.value("min"));
    h.worldMax = point(world.value("max"));
    const QJsonObject r = o.value("rover").toObject();
    h.name = r.value("name").toString();
    h.length = r.value("length").toDouble();
    h.width = r.value("width").toDouble();
    h.height = r.value("height").toDouble();
    h.trackGap = r.value("track_gap").toDouble();
    h.clearance = r.value("clearance").toDouble();
    h.maxSpeed = r.value("max_speed").toDouble();
    h.turnRate = r.value("turn_rate").toDouble();
    h.reach = r.value("reach").toDouble();
    h.collector = r.value("collector").toBool();
    for (const QJsonValue &v : o.value("tof").toArray()) {
        const QJsonObject t = v.toObject();
        h.tof.append({t.value("name").toString(), xy(t), t.value("angle").toDouble(), t.value("range").toDouble(),
                      t.value("fov").toDouble()});
    }
    const QJsonObject lidar = o.value("lidar").toObject();
    h.lidarRays = lidar.value("rays").toInt();
    h.lidarRange = lidar.value("range").toDouble();
    h.lidarMount = xy(lidar);
    const QJsonObject camera = o.value("camera").toObject();
    h.cameraRange = camera.value("range").toDouble();
    h.cameraFov = camera.value("fov").toDouble();
    return h;
}

RoverTelemetry RoverTelemetry::fromJson(const QJsonObject &o)
{
    RoverTelemetry t;
    t.time = o.value("t").toDouble();
    t.rover = o.value("rover").toString();
    t.index = o.value("index").toInt();
    const QJsonObject pose = o.value("pose").toObject();
    t.position = xy(pose);
    t.heading = pose.value("heading").toDouble();
    const QJsonObject motion = o.value("motion").toObject();
    t.speed = motion.value("speed").toDouble();
    t.angularSpeed = motion.value("angular").toDouble();
    t.accelX = motion.value("ax").toDouble();
    t.accelY = motion.value("ay").toDouble();
    t.mode = o.value("mode").toString();
    t.target = o.value("target").toString();
    for (const QJsonValue &v : o.value("route").toArray())
        t.route.append(point(v));
    for (const QJsonValue &v : o.value("cargo").toArray())
        t.cargo.append(v.toString());
    t.samplesLeft = o.value("samples_left").toInt();
    t.tof = ranges(o.value("tof"));
    t.lidar = ranges(o.value("lidar"));
    t.lidarKinds = o.value("lidar_kinds").toString();
    for (const QJsonValue &v : o.value("obstacles").toArray()) {
        const QJsonObject b = v.toObject();
        t.obstacles.append({b.value("kind").toString(), b.value("name").toString(), b.value("d").toDouble(),
                            b.value("bearing").toDouble(), xy(b), b.value("blocking").toBool()});
    }
    for (const QJsonValue &v : o.value("samples").toArray()) {
        const QJsonObject s = v.toObject();
        t.samples.append({s.value("name").toString(), xy(s), s.value("r").toDouble(), s.value("h").toDouble(),
                          s.value("d").toDouble(), s.value("bearing").toDouble(), s.value("drive_over").toBool(),
                          s.value("in_reach").toBool()});
    }
    for (const QJsonValue &v : o.value("rovers").toArray()) {
        const QJsonObject r = v.toObject();
        t.rovers.append({r.value("name").toString(), xy(r), r.value("heading").toDouble(),
                         r.value("length").toDouble(), r.value("width").toDouble()});
    }
    for (const QJsonValue &v : o.value("log").toArray()) {
        const QJsonObject l = v.toObject();
        t.log.append({l.value("level").toString() == "warning", l.value("text").toString()});
    }
    return t;
}
