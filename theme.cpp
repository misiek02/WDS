#include "theme.hh"

#include <QApplication>
#include <QFontDatabase>
#include <QPalette>
#include <QStyleFactory>

namespace {

QString family()
{
    static QString name;
    if (name.isEmpty()) {
        for (const char *file : {":/assets/fonts/Inter-Regular.ttf",
                                 ":/assets/fonts/Inter-Medium.ttf",
                                 ":/assets/fonts/Inter-SemiBold.ttf"}) {
            const int id = QFontDatabase::addApplicationFont(file);
            if (id >= 0 && name.isEmpty())
                name = QFontDatabase::applicationFontFamilies(id).value(0);
        }
        if (name.isEmpty())
            name = QApplication::font().family();
    }
    return name;
}

QString hex(const QColor &c) { return c.name(QColor::HexRgb); }

}

QFont Theme::font(int pixelSize, QFont::Weight weight)
{
    QFont f(family());
    f.setPixelSize(pixelSize);
    f.setWeight(weight);
    f.setHintingPreference(QFont::PreferNoHinting);
    return f;
}

QFont Theme::numberFont(int pixelSize, QFont::Weight weight)
{
    QFont f = font(pixelSize, weight);
    f.setFeature(QFont::Tag("tnum"), 1);
    return f;
}

void Theme::apply(QApplication &app)
{
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setFont(font(13));

    QPalette p;
    p.setColor(QPalette::Window, Ground);
    p.setColor(QPalette::WindowText, Text);
    p.setColor(QPalette::Base, Panel);
    p.setColor(QPalette::AlternateBase, PanelRaised);
    p.setColor(QPalette::Text, Text);
    p.setColor(QPalette::PlaceholderText, TextFaint);
    p.setColor(QPalette::Button, PanelRaised);
    p.setColor(QPalette::ButtonText, Text);
    p.setColor(QPalette::Highlight, Accent);
    p.setColor(QPalette::HighlightedText, Qt::white);
    p.setColor(QPalette::ToolTipBase, PanelRaised);
    p.setColor(QPalette::ToolTipText, Text);
    p.setColor(QPalette::Link, Accent);
    p.setColor(QPalette::Mid, Border);
    p.setColor(QPalette::Dark, Ground);
    p.setColor(QPalette::Disabled, QPalette::Text, TextFaint);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, TextFaint);
    p.setColor(QPalette::Disabled, QPalette::WindowText, TextFaint);
    app.setPalette(p);

    app.setStyleSheet(QStringLiteral(R"(
        QMainWindow, QDialog, QMessageBox { background: %1; }
        QMenuBar { background: %2; color: %4; border-bottom: 1px solid %3; padding: 2px 8px; }
        QMenuBar::item { padding: 5px 10px; border-radius: 4px; background: transparent; }
        QMenuBar::item:selected { background: %5; color: %6; }
        QMenu { background: %5; color: %6; border: 1px solid %3; border-radius: 6px; padding: 4px; }
        QMenu::item { padding: 6px 24px 6px 10px; border-radius: 4px; }
        QMenu::item:selected { background: %7; color: white; }
        QMenu::icon { padding-left: 8px; }
        QToolTip { background: %5; color: %6; border: 1px solid %3; padding: 4px 8px; }

        #TopBar { background: %2; border-bottom: 1px solid %3; }
        #AppName { color: %6; }
        #AppMeta { color: %4; }
        QToolButton#TopBarMenu { color: %4; background: transparent; border: 1px solid transparent; border-radius: 6px; padding: 6px 10px; }
        QToolButton#TopBarMenu:hover, QToolButton#TopBarMenu:open { color: %6; background: %5; border-color: %3; }
        QToolButton#TopBarMenu { padding-right: 24px; }
        QToolButton#TopBarMenu::menu-indicator { image: url(:/assets/chevron-down.svg); subcontrol-origin: padding; subcontrol-position: center right; right: 9px; width: 10px; height: 10px; }

        #Panel { background: %8; border: 1px solid %3; border-radius: 8px; }
        #PanelTitle { color: %6; }
        #PanelMeta { color: %4; }

        QPushButton {
            background: %5; color: %6; border: 1px solid %3;
            border-radius: 6px; padding: 7px 16px; min-height: 18px;
        }
        QPushButton:hover { background: %9; }
        QPushButton:pressed { background: %3; }
        QPushButton:focus { outline: none; border-color: %7; }
        QPushButton:disabled { color: %10; }
        QPushButton#Primary { background: %7; border-color: %7; color: white; font-weight: 600; }
        QPushButton#Primary:hover { background: %11; border-color: %11; }
        QPushButton#Primary:pressed { background: %7; }
        QPushButton#Primary:focus { border-color: white; }
        QPushButton#Danger { background: transparent; border-color: %3; color: %6; font-weight: 600; }
        QPushButton#Danger:hover { border-color: %12; color: %12; }

        #Segments { background: %1; border: 1px solid %3; border-radius: 7px; }
        QPushButton#Segment { background: transparent; border: none; color: %4; padding: 5px 14px; border-radius: 5px; min-height: 16px; }
        QPushButton#Segment:hover { color: %6; }
        QPushButton#Segment:checked { background: %5; color: %6; font-weight: 600; }

        QLineEdit {
            background: %1; color: %6; border: 1px solid %3; border-radius: 6px;
            padding: 7px 10px; selection-background-color: %7;
        }
        QLineEdit:focus { border-color: %7; }
        QLineEdit:disabled { color: %10; }
        QPlainTextEdit#Log { background: %1; color: %6; border: 1px solid %3; border-radius: 6px; padding: 4px 6px; }

        QTreeWidget#Detections { background: transparent; color: %6; border: none; outline: none; }
        QTreeWidget#Detections::item { padding: 3px 4px; border: none; }
        QHeaderView::section {
            background: transparent; color: %10; border: none; border-bottom: 1px solid %3;
            padding: 4px 4px 6px 4px; font-weight: 500;
        }

        QTabWidget#PanelTabs::pane { border: none; }
        QTabWidget#PanelTabs QTabBar::tab {
            background: transparent; color: %4; border: none; border-bottom: 2px solid transparent;
            padding: 4px 12px 6px 12px; margin-right: 4px;
        }
        QTabWidget#PanelTabs QTabBar::tab:selected { color: %6; border-bottom-color: %7; font-weight: 600; }
        QTabWidget#PanelTabs QTabBar::tab:hover { color: %6; }

        QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
        QScrollBar::handle:vertical { background: %3; border-radius: 3px; min-height: 24px; }
        QScrollBar::handle:vertical:hover { background: %10; }
        QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
        QScrollBar::handle:horizontal { background: %3; border-radius: 3px; min-width: 24px; }
        QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
        QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
    )")
        .arg(hex(Ground), hex(Bar), hex(Border), hex(TextMuted), hex(PanelRaised), hex(Text),
             hex(Accent), hex(Panel), hex(QColor(0x2a, 0x2f, 0x38)), hex(TextFaint), hex(AccentHover))
        .arg(hex(Stopped)));
}
