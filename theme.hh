#ifndef THEME_HH
#define THEME_HH

#include <QColor>
#include <QFont>

class QApplication;

/**
 * @brief Shared colours, fonts and the application style sheet.
 *
 * Dark telemetry dashboard: near-black ground, lifted panels, one blue accent.
 */
namespace Theme {

inline const QColor Ground      {0x10, 0x12, 0x16};
inline const QColor Bar         {0x15, 0x17, 0x1c};
inline const QColor Panel       {0x19, 0x1c, 0x22};
inline const QColor PanelRaised {0x21, 0x25, 0x2c};
inline const QColor Border      {0x2a, 0x2f, 0x37};
inline const QColor Track       {0x2c, 0x31, 0x3a};
inline const QColor Grid        {0x24, 0x28, 0x2f};
inline const QColor Text        {0xe3, 0xe6, 0xec};
inline const QColor TextMuted   {0x8d, 0x96, 0xa5};
inline const QColor TextFaint   {0x5d, 0x65, 0x72};
inline const QColor Accent      {0x4c, 0x8d, 0xff};
inline const QColor AccentHover {0x66, 0x9e, 0xff};
inline const QColor SeriesX     {0x4c, 0x8d, 0xff};
inline const QColor SeriesY     {0xf0, 0xa4, 0x3c};
inline const QColor Ok          {0x3c, 0xb7, 0x86};
inline const QColor Stopped     {0xe5, 0x53, 0x56};

/** @brief Loads bundled fonts, sets the Fusion style, palette and style sheet. */
void apply(QApplication &app);

/** @brief UI font in the given pixel size and weight. */
QFont font(int pixelSize, QFont::Weight weight = QFont::Normal);

/** @brief Same as font(), with tabular (fixed-width) figures for live numbers. */
QFont numberFont(int pixelSize, QFont::Weight weight = QFont::Medium);

}

#endif // THEME_HH
