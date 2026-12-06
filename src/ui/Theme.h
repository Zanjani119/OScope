#ifndef THEME_H
#define THEME_H

#include <QObject>
#include <QColor>
#include <QString>

struct ThemeColors
{
    // Surfaces
    QString windowBg;
    QString sidebarBg;
    QString headerBg;
    QString cardBg;
    QString controlBg;
    QString controlHoverBg;
    QString controlPressedBg;
    QString tableAltBg;
    QString tableHeaderBg;
    QString gridLine;
    QString scrollHandle;
    QString scrollHandleHover;

    // Text
    QString textPrimary;
    QString textSecondary;
    QString textOnAccent;

    // Accents
    QString accentBlue;
    QString accentBlueHover;
    QString accentBluePressed;
    QString accentGreen;
    QString accentPurple;
    QString accentAmber;
    QString accentRed;
    QString accentRedHover;
    QString accentRedPressed;
    QString accentCyan;

    // Table selection
    QString selectionBg;
    QString selectionText;

    // Semantic table cells (solid colors, no opacity)
    QString hitBg;
    QString hitText;
    QString faultBg;
    QString faultText;
    QString replaceBg;
    QString replaceText;

    // Gantt idle
    QString ganttIdleBg;
    QString ganttIdleText;
};

class ThemeManager : public QObject
{
    Q_OBJECT

public:
    static ThemeManager &instance();

    bool isDark() const;
    void setDark(bool dark);
    void toggleTheme();

    const ThemeColors &colors() const;
    QString buildStyleSheet() const;

signals:
    void themeChanged(bool isDark);

private:
    explicit ThemeManager(QObject *parent = nullptr);
    void updateColors();

    bool darkMode = true;
    ThemeColors currentColors;
};

#endif
