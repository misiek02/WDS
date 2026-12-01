#include "tcpserv.hh"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>

TcpServ::TcpServ(QWidget *parent)
    : QWidget{parent}, server(new QTcpServer(this)), xEdit(nullptr), yEdit(nullptr), sendButton(nullptr), active(false)
{
    new QVBoxLayout(this);

    // xEdit = new QLineEdit(this);
    // xEdit->setPlaceholderText("Enter X value");
    // yEdit = new QLineEdit(this);
    // yEdit->setPlaceholderText("Enter Y value");

    // sendButton = new QPushButton("Send Coordinates", this);

    // layout->addWidget(xEdit);
    // layout->addWidget(yEdit);
    // layout->addWidget(sendButton);

    // The listening state is shown in the top bar (see Canvas), not in a popup.
    connect(server, &QTcpServer::newConnection, this, &TcpServ::newConnection);
    activateServer();

  //  connect(sendButton, &QPushButton::clicked, this, &TcpServ::sendData);
}

void TcpServ::Read_Data_From_Socket() {
    QTcpSocket *s = qobject_cast<QTcpSocket*>(sender());
    if (!s)
        return;
    if (!active) {
        s->readAll();  // server stopped: drop incoming data
        return;
    }
    // TCP delivers a byte stream, not messages: keep the unfinished tail for the next read.
    QByteArray &buffer = m_pending[s];
    buffer += s->readAll();
    qsizetype end;
    while ((end = buffer.indexOf('\n')) >= 0) {
        const QByteArray line = buffer.left(end).trimmed();
        buffer.remove(0, end + 1);
        if (!line.isEmpty())
            handleLine(line);
    }
    if (buffer.size() > 1 << 20)  // not a line-based peer
        buffer.clear();
}

void TcpServ::handleLine(const QByteArray &line) {
    // Mars rover simulator: one JSON object per line.
    if (line.startsWith('{')) {
        QJsonParseError error;
        const QJsonDocument doc = QJsonDocument::fromJson(line, &error);
        if (error.error != QJsonParseError::NoError || !doc.isObject()) {
            qDebug() << "Invalid JSON from robot:" << error.errorString();
            return;
        }
        const QJsonObject o = doc.object();
        const QString type = o.value("type").toString();
        if (type == "hello") {
            emit roverHello(RoverHello::fromJson(o));
        } else if (type == "telemetry") {
            const RoverTelemetry t = RoverTelemetry::fromJson(o);
            emit roverTelemetry(t);
            // Feed the classic panels too, in their units.
            emit accelerationXChanged(float(t.accelX));
            emit accelerationYChanged(float(t.accelY));
            emit valueXChanged(float(t.position.x()));
            emit valueYChanged(float(t.position.y()));
            emit valueAngleChanged(float(t.heading));
        }
        return;
    }

    // KOTY robot: 9 space-separated numbers.
    const QList<QByteArray> values = line.simplified().split(' ');
    if (values.size() < 9)
        return;
    float v[9];
    for (int i = 0; i < 9; ++i) {
        bool ok = false;
        v[i] = values[i].toFloat(&ok);
        if (!ok) {
            qDebug() << "Failed to convert value to float:" << values[i];
            return;
        }
    }
    emit accelerationXChanged(v[0]);
    emit accelerationYChanged(v[1]);
    emit valueSharpChanged(int(v[2]));
    emit valueTof1Changed(int(v[3]));
    emit valueTof2Changed(int(v[4]));
    emit valueXChanged(v[5]);
    emit valueYChanged(v[6]);
    emit valueAngleChanged(v[7]);
    emit valueSpeedChanged(v[8]);
}

void TcpServ::sendCommand(const QString &line) {
    const QByteArray data = line.trimmed().toUtf8() + '\n';
    for (QTcpSocket *socket : std::as_const(Client_Connection_List))
        socket->write(data);
}

void TcpServ::newConnection() {
    while (server->hasPendingConnections()) {
        Add_New_Client_Connection(server->nextPendingConnection());
    }
}

void TcpServ::Add_New_Client_Connection(QTcpSocket *s) {
    if (!s) {
        qDebug() << "Add_New_Client_Connection: Invalid socket";
        return;
    }

    Client_Connection_List.append(s);
    connect(s, &QTcpSocket::readyRead, this, &TcpServ::Read_Data_From_Socket);
    connect(s, &QTcpSocket::disconnected, this, [this, s]() {
        Client_Connection_List.removeAll(s);
        m_pending.remove(s);
        s->deleteLater();
        emit clientsChanged();
    });
    emit clientsChanged();

   // QString Client = "Client " + QString::number(s->socketDescriptor()) + " Connected.";
    //qDebug() << Client;
}

void TcpServ::sendDataToSocket(const QByteArray &data) {

    foreach(QTcpSocket *socket, Client_Connection_List){
        socket->write(data);
        qDebug() << data << "\n";

    }
}

void TcpServ::sendData() {
    if (!xEdit || !yEdit)
        return;
    bool xOk, yOk;
    float x = xEdit->text().toFloat(&xOk);
    float y = yEdit->text().toFloat(&yOk);

    if (xOk && yOk) {
        QByteArray data = QString("%1 %2 \n").arg(x).arg(y).toUtf8();
        sendDataToSocket(data);
    } else {
        QMessageBox::warning(this, "Input Error", "Please enter valid float values for X and Y.");
    }
}


bool TcpServ::isActive() const
{
    return active;
}

bool TcpServ::hasClient() const
{
    return !Client_Connection_List.isEmpty();
}

bool TcpServ::isListening() const
{
    return server->isListening();
}

void TcpServ::activateServer()
{
    m_listenFailed = !server->isListening() && !server->listen(QHostAddress::Any, 8080);
    if (m_listenFailed)
        qWarning() << "TCP server failed to listen on port 8080:" << server->errorString();
    active = server->isListening();
}


void TcpServ::deactivateServer()
{
    active = false;
    server->close();
    // Disconnecting emits clientsChanged() for every robot via the disconnected handler.
    const auto clients = Client_Connection_List;
    for (QTcpSocket *socket : clients)
        socket->disconnectFromHost();
}
