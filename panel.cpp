#include "panel.hh"
#include "theme.hh"

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

Panel::Panel(const QString &title, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("Panel");
    setAttribute(Qt::WA_StyledBackground, true);

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(16, 12, 16, 16);
    outer->setSpacing(12);

    auto *header = new QHBoxLayout();
    header->setSpacing(8);
    auto *titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("PanelTitle");
    titleLabel->setFont(Theme::font(13, QFont::DemiBold));
    m_meta = new QLabel(this);
    m_meta->setObjectName("PanelMeta");
    m_meta->setFont(Theme::font(12));
    m_meta->hide();
    header->addWidget(titleLabel);
    header->addStretch(1);
    header->addWidget(m_meta);
    outer->addLayout(header);

    m_body = new QVBoxLayout();
    m_body->setContentsMargins(0, 0, 0, 0);
    m_body->setSpacing(12);
    outer->addLayout(m_body, 1);
}

void Panel::setMeta(const QString &meta)
{
    m_meta->setText(meta);
    m_meta->setVisible(!meta.isEmpty());
}

void Panel::addBody(QWidget *widget, int stretch)
{
    m_body->addWidget(widget, stretch);
}
