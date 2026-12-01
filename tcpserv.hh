#ifndef TCPSERV_HH
#define TCPSERV_HH

#include <QWidget>
#include <QTcpServer>
#include <QTcpSocket>
#include <QLineEdit>
#include <QPushButton>
#include <QVector>
#include <QHash>
#include "rovertelemetry.hh"
// https://www.youtube.com/watch?v=YIsALDZEQ7o&t=912s


/**
 * @file tcpserv.hh
 * @brief Definition of the TcpServclass
 *
 * This file contains the class definition.
 */


/**
 * @brief Responsible for creating a server robot connects to
 */
class TcpServ : public QWidget {
    Q_OBJECT

public:

    /**
     * @brief Checks if server is active
     */
    bool isActive() const;

    /**
     * @brief Checks if the TCP socket is listening on port 8080
     */
    bool isListening() const;

    /**
     * @brief True when the last attempt to listen on port 8080 failed (port taken)
     */
    bool listenFailed() const { return m_listenFailed; }

    /**
     * @brief Checks if at least one robot (client socket) is connected
     */
    bool hasClient() const;

    /**
     * @brief Starts the server
     */
    void activateServer();

    /**
     * @brief Stops the server
     */
    void deactivateServer();
    /**
     * @brief Constructor for TcpServ class
     * @param parent - pointer to parent widget, default is nullptr
     */
    explicit TcpServ(QWidget *parent = nullptr);

signals:
    /**
     * @brief valueSharpChanged informs about new data arrival
     * @param value - new distance reading - int
     */
    void valueSharpChanged(int value);
    /**
     * @brief valueTof1Changed informs about new data arrival for sensor ToF1
     * @param value - new distance reading - int
     */
    void valueTof1Changed(int value);
    /**
     * @brief valueTof2Changed informs about new data arrival for sensor ToF2
     * @param value - new distance reading - int
     */
    void valueTof2Changed(int value);
    /**
     * @brief valueXChanged informs about new X coordinate data
     * @param value - pew X coordinate - float
     */
    void valueXChanged(float value);
    /**
     * @brief valueYChanged informs about new Y coordinate data
     * @param value - new Y coordinate - float
     */
    void valueYChanged(float value);
    /**
     * @brief valueAngleChanged informs about new angle data
     * @param value - new angle - float
     */
    void valueAngleChanged(float value);

    /**
     * @brief accelerationXChanged informs about new acceleration data in X axis
     * @param value - new y axis acceleration - float
     */
    void accelerationXChanged(float value);

    /**
     * @brief accelerationXChanged informs about new acceleration data in X axis
     * @param value - new y axis acceleration - float
     */
    void accelerationYChanged(float value);

    /**
     * @brief ValueSpeedChanged informs about new speed data data
     * @param value - new speed data - float
     */
    void valueSpeedChanged(float value);

    /**
     * @brief Emitted when a robot connects or disconnects
     */
    void clientsChanged();

    /**
     * @brief A Mars rover simulator introduced itself (world, rover geometry, sensors)
     */
    void roverHello(const RoverHello &hello);

    /**
     * @brief New telemetry frame from the Mars rover simulator
     */
    void roverTelemetry(const RoverTelemetry &frame);

public slots:
    /**
     * @brief Sends one command line (e.g. "auto", "drive 20") to every connected robot
     */
    void sendCommand(const QString &line);

private slots:
    /**
     * @brief Slot to handle new incoming connections
     */
    void newConnection();
    /**
     * @brief Slot to read data from the socket
     */
    void Read_Data_From_Socket();
    /**
     * @brief Slot to send data through the socket
     */
    void sendData();
    /**
     * @brief Slot to add a new client connection
     * @param s - pointer to the new QTcpSocket
     */
    void Add_New_Client_Connection(QTcpSocket *s);
    /**
     * @brief Slot to send data to a specific socket
     * @param data - data to send
     */
    void sendDataToSocket(const QByteArray &data);


private:
    QTcpServer *server;                        ///< TCP server instance
    QLineEdit *xEdit;                          ///< Line edit for X coordinate input
    QLineEdit *yEdit;                          ///< Line edit for Y coordinate input
    QPushButton *sendButton;                   ///< Button to send data
    QVector<QTcpSocket*> Client_Connection_List; ///< List of client connections
    QHash<QTcpSocket*, QByteArray> m_pending;  ///< Incomplete line per client
    void handleLine(const QByteArray &line);
    bool active; // Server active status
    bool m_listenFailed = false;
};

#endif // TCPSERV_HH
