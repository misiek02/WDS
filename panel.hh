#ifndef PANEL_HH
#define PANEL_HH

#include <QFrame>

class QLabel;
class QVBoxLayout;

/**
 * @brief A titled dashboard panel: header row (title, optional meta text) and a body.
 */
class Panel : public QFrame
{
    Q_OBJECT
public:
    explicit Panel(const QString &title, QWidget *parent = nullptr);

    /** @brief Small muted text on the right side of the header (units, hints). */
    void setMeta(const QString &meta);

    /** @brief Adds a widget to the panel body. */
    void addBody(QWidget *widget, int stretch = 0);

    /** @brief Body layout, for custom arrangements. */
    QVBoxLayout *body() const { return m_body; }

private:
    QLabel *m_meta;
    QVBoxLayout *m_body;
};

#endif // PANEL_HH
