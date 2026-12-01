#ifndef CANVAS_HH
#define CANVAS_HH

#include <QWidget>
#include "distancesensors.hh"
#include "gyroscope.hh"
#include "speedometer.hh"
#include "tcpserv.hh"
#include "model3d.hh"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTranslator>
#include <functional>


class Canvas : public QWidget
{
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr);

    /** @brief Places a widget in the top bar, left of the server status. */
    void addTopBarWidget(QWidget *widget);

    /** @brief Shows a short problem message in the status pill for a few seconds. */
    void showNotice(const QString &text);

private:
    QHBoxLayout *m_topBarLayout = nullptr;
    int m_topBarInsertAt = 0;
    std::function<void()> m_refresh;
    QWidget *m_status = nullptr;
signals:
};

#endif // CANVAS_HH
