#include "Theme.h"

#include <QSettings>

ThemeManager &ThemeManager::instance()
{
    static ThemeManager manager;
    return manager;
}

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
{
    QSettings settings("OScope", "OScope");
    QString saved = settings.value("ui/theme", "dark").toString();
    darkMode = (saved != "light");
    updateColors();
}

bool ThemeManager::isDark() const
{
    return darkMode;
}

void ThemeManager::setDark(bool dark)
{
    if (darkMode == dark)
        return;

    darkMode = dark;
    QSettings settings("OScope", "OScope");
    settings.setValue("ui/theme", darkMode ? "dark" : "light");

    updateColors();
    emit themeChanged(darkMode);
}

void ThemeManager::toggleTheme()
{
    setDark(!darkMode);
}

const ThemeColors &ThemeManager::colors() const
{
    return currentColors;
}

void ThemeManager::updateColors()
{
    if (darkMode)
    {
        currentColors = ThemeColors{
            // Surfaces
            "#111317", // windowBg
            "#16191F", // sidebarBg
            "#16191F", // headerBg
            "#1C2028", // cardBg
            "#262B36", // controlBg
            "#323947", // controlHoverBg
            "#1F242E", // controlPressedBg
            "#191D24", // tableAltBg
            "#232832", // tableHeaderBg
            "#2B313D", // gridLine
            "#363D4B", // scrollHandle
            "#4A5366", // scrollHandleHover

            // Text
            "#F1F5F9", // textPrimary
            "#94A3B8", // textSecondary
            "#FFFFFF", // textOnAccent

            // Accents
            "#2563EB", // accentBlue
            "#3B82F6", // accentBlueHover
            "#1D4ED8", // accentBluePressed
            "#22C55E", // accentGreen
            "#8B5CF6", // accentPurple
            "#F59E0B", // accentAmber
            "#B91C1C", // accentRed
            "#DC2626", // accentRedHover
            "#991B1B", // accentRedPressed
            "#06B6D4", // accentCyan

            // Selection
            "#1E3A5F", // selectionBg
            "#FFFFFF", // selectionText

            // Semantic cells
            "#1B3B2B", // hitBg
            "#86EFAC", // hitText
            "#3D1F24", // faultBg
            "#FCA5A5", // faultText
            "#3D2E16", // replaceBg
            "#FCD34D", // replaceText

            // Gantt idle
            "#262B36", // ganttIdleBg
            "#94A3B8"  // ganttIdleText
        };
    }
    else
    {
        currentColors = ThemeColors{
            // Surfaces
            "#F1F5F9", // windowBg
            "#FFFFFF", // sidebarBg
            "#FFFFFF", // headerBg
            "#FFFFFF", // cardBg
            "#E2E8F0", // controlBg
            "#CBD5E1", // controlHoverBg
            "#B8C4D4", // controlPressedBg
            "#F8FAFC", // tableAltBg
            "#E8EEF5", // tableHeaderBg
            "#E2E8F0", // gridLine
            "#CBD5E1", // scrollHandle
            "#94A3B8", // scrollHandleHover

            // Text
            "#0F172A", // textPrimary
            "#64748B", // textSecondary
            "#FFFFFF", // textOnAccent

            // Accents
            "#2563EB", // accentBlue
            "#1D4ED8", // accentBlueHover
            "#1E40AF", // accentBluePressed
            "#16A34A", // accentGreen
            "#7C3AED", // accentPurple
            "#D97706", // accentAmber
            "#DC2626", // accentRed
            "#B91C1C", // accentRedHover
            "#991B1B", // accentRedPressed
            "#0891B2", // accentCyan

            // Selection
            "#DBEAFE", // selectionBg
            "#1E3A8A", // selectionText

            // Semantic cells
            "#DCFCE7", // hitBg
            "#166534", // hitText
            "#FEE2E2", // faultBg
            "#991B1B", // faultText
            "#FEF3C7", // replaceBg
            "#92400E", // replaceText

            // Gantt idle
            "#E2E8F0", // ganttIdleBg
            "#475569"  // ganttIdleText
        };
    }
}

QString ThemeManager::buildStyleSheet() const
{
    const ThemeColors &c = currentColors;
    const QString iconTheme = darkMode ? "dark" : "light";

    QString qss = R"(
        QMainWindow, QWidget#mainArea, QWidget#pageRoot, QWidget#scrollContent {
            background: {{windowBg}};
            color: {{textPrimary}};
        }

        QWidget {
            color: {{textPrimary}};
            font-size: 13px;
        }

        QFrame#sidebar {
            background: {{sidebarBg}};
            border: none;
        }

        QFrame#header {
            background: {{headerBg}};
            border: none;
        }

        QLabel#logo {
            color: {{textPrimary}};
            font-size: 20px;
            font-weight: 700;
            background: transparent;
        }

        QLabel#headerTitle {
            color: {{textPrimary}};
            font-size: 16px;
            font-weight: 600;
            background: transparent;
        }

        QLabel#versionLabel {
            color: {{textSecondary}};
            font-size: 11px;
            background: transparent;
        }

        QPushButton#navButton {
            color: {{textSecondary}};
            background: transparent;
            border: none;
            border-radius: 6px;
            padding: 9px 12px;
            text-align: left;
            font-size: 13px;
            font-weight: 500;
        }

        QPushButton#navButton:hover {
            background: {{controlBg}};
            color: {{textPrimary}};
        }

        QPushButton#navButton:checked {
            background: {{accentBlue}};
            color: {{textOnAccent}};
            font-weight: 600;
        }

        QPushButton#themeToggleButton {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 6px;
            padding: 7px 12px;
            font-size: 12px;
            font-weight: 600;
        }

        QPushButton#themeToggleButton:hover {
            background: {{controlHoverBg}};
        }

        QPushButton#themeToggleButton:pressed {
            background: {{controlPressedBg}};
        }

        QFrame#card, QFrame#metricCard, QFrame#contentCard, QFrame#schedulerCard, QFrame#infoCard {
            background: {{cardBg}};
            border: none;
            border-radius: 8px;
        }

        QFrame#subCard {
            background: {{tableAltBg}};
            border: none;
            border-radius: 6px;
        }

        QLabel#pageTitle {
            color: {{textPrimary}};
            font-size: 22px;
            font-weight: 700;
            background: transparent;
        }

        QLabel#sectionTitle {
            color: {{textPrimary}};
            font-size: 14px;
            font-weight: 600;
            background: transparent;
        }

        QLabel#cardTitle {
            color: {{textSecondary}};
            font-size: 12px;
            font-weight: 600;
            background: transparent;
        }

        QLabel#metricValue {
            color: {{textPrimary}};
            font-size: 26px;
            font-weight: 700;
            background: transparent;
        }

        QLabel#metricValueSmall {
            color: {{textPrimary}};
            font-size: 20px;
            font-weight: 700;
            background: transparent;
        }

        QLabel#mutedText {
            color: {{textSecondary}};
            font-size: 12px;
            background: transparent;
        }

        QLabel#infoValue {
            color: {{textPrimary}};
            font-size: 12px;
            font-weight: 600;
            background: transparent;
        }

        /* Secondary buttons */
        QPushButton {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 6px;
            padding: 8px 14px;
            font-size: 12px;
            font-weight: 600;
        }

        QPushButton:hover {
            background: {{controlHoverBg}};
        }

        QPushButton:pressed {
            background: {{controlPressedBg}};
        }

        /* Primary action button */
        QPushButton#primaryButton {
            background: {{accentBlue}};
            color: {{textOnAccent}};
        }

        QPushButton#primaryButton:hover {
            background: {{accentBlueHover}};
        }

        QPushButton#primaryButton:pressed {
            background: {{accentBluePressed}};
        }

        /* Destructive / Danger button */
        QPushButton#dangerButton {
            background: {{accentRed}};
            color: {{textOnAccent}};
        }

        QPushButton#dangerButton:hover {
            background: {{accentRedHover}};
        }

        QPushButton#dangerButton:pressed {
            background: {{accentRedPressed}};
        }

        /* Inputs & Dropdowns */
        QLineEdit {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 6px;
            padding: 7px 10px;
            min-height: 22px;
            font-size: 12px;
        }

        QLineEdit:focus {
            background: {{controlHoverBg}};
        }

        QComboBox {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 6px;
            padding: 7px 30px 7px 10px;
            min-height: 22px;
            font-size: 12px;
            font-weight: 500;
        }

        QComboBox:hover, QComboBox:on, QComboBox:focus {
            background: {{controlHoverBg}};
        }

        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: center right;
            width: 26px;
            border: none;
            background: transparent;
        }

        QComboBox::down-arrow {
            image: url(:/icons/chevron-down-{{iconTheme}}.png);
            width: 12px;
            height: 12px;
        }

        QComboBox QAbstractItemView {
            background: {{cardBg}};
            color: {{textPrimary}};
            border: 1px solid {{gridLine}};
            border-radius: 6px;
            padding: 4px;
            selection-background-color: {{selectionBg}};
            selection-color: {{selectionText}};
            outline: none;
        }

        QComboBox QAbstractItemView::item {
            padding: 6px 10px;
            border-radius: 4px;
            min-height: 24px;
        }

        QSpinBox {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 6px;
            padding: 7px 26px 7px 10px;
            min-height: 22px;
            font-size: 12px;
        }

        QSpinBox:focus {
            background: {{controlHoverBg}};
        }

        QSpinBox::up-button, QSpinBox::down-button {
            subcontrol-origin: border;
            background: transparent;
            border: none;
            width: 22px;
        }

        QSpinBox::up-button {
            subcontrol-position: top right;
            height: 17px;
        }

        QSpinBox::down-button {
            subcontrol-position: bottom right;
            height: 17px;
        }

        QSpinBox::up-button:hover, QSpinBox::down-button:hover {
            background: {{controlHoverBg}};
        }

        QSpinBox::up-arrow {
            image: url(:/icons/chevron-up-{{iconTheme}}.png);
            width: 10px;
            height: 10px;
        }

        QSpinBox::down-arrow {
            image: url(:/icons/chevron-down-{{iconTheme}}.png);
            width: 10px;
            height: 10px;
        }

        /* Tables & Rounded Headers */
        QTableWidget {
            background: {{cardBg}};
            alternate-background-color: {{tableAltBg}};
            border: none;
            border-radius: 6px;
            gridline-color: {{gridLine}};
            color: {{textPrimary}};
            font-size: 12px;
            selection-background-color: {{selectionBg}};
            selection-color: {{selectionText}};
            outline: none;
        }

        QTableWidget::item {
            padding: 9px 12px;
            border: none;
        }

        QTableWidget QLineEdit {
            background: {{controlBg}};
            color: {{textPrimary}};
            border: none;
            border-radius: 4px;
            padding: 2px 8px;
            min-height: 0px;
            margin: 2px 4px;
            font-size: 12px;
        }

        QHeaderView {
            background: transparent;
            border: none;
        }

        QHeaderView::section:horizontal {
            background: {{tableHeaderBg}};
            color: {{textSecondary}};
            border: none;
            border-bottom: 1px solid {{gridLine}};
            padding: 10px 12px;
            font-size: 12px;
            font-weight: 600;
        }

        QHeaderView::section:horizontal:first {
            border-top-left-radius: 6px;
        }

        QHeaderView::section:horizontal:last {
            border-top-right-radius: 6px;
        }

        QHeaderView::section:horizontal:only-one {
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }

        QHeaderView::up-arrow {
            image: url(:/icons/chevron-up-{{iconTheme}}.png);
            width: 10px;
            height: 10px;
            padding-right: 4px;
        }

        QHeaderView::down-arrow {
            image: url(:/icons/chevron-down-{{iconTheme}}.png);
            width: 10px;
            height: 10px;
            padding-right: 4px;
        }

        QHeaderView::section:vertical {
            background: {{tableHeaderBg}};
            color: {{textSecondary}};
            border: none;
            border-right: 1px solid {{gridLine}};
            padding: 8px 12px;
            font-size: 12px;
            font-weight: 600;
        }

        QHeaderView::section:vertical:last {
            border-bottom-left-radius: 6px;
        }

        QTableCornerButton::section {
            background: {{tableHeaderBg}};
            border: none;
            border-top-left-radius: 6px;
            border-bottom: 1px solid {{gridLine}};
            border-right: 1px solid {{gridLine}};
        }

        /* Tabs */
        QTabWidget::pane {
            border: none;
            background: transparent;
        }

        QTabBar::tab {
            background: transparent;
            padding: 9px 18px;
            color: {{textSecondary}};
            font-size: 13px;
            font-weight: 600;
            border: none;
            border-bottom: 2px solid transparent;
        }

        QTabBar::tab:hover {
            color: {{textPrimary}};
        }

        QTabBar::tab:selected {
            color: {{accentBlue}};
            border-bottom: 2px solid {{accentBlue}};
        }

        /* Scroll Areas & Scrollbars */
        QScrollArea {
            background: transparent;
            border: none;
        }

        QAbstractScrollArea::corner {
            background: transparent;
            border: none;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 10px;
            margin: 2px 2px 2px 2px;
        }

        QScrollBar::handle:vertical {
            background: {{scrollHandle}};
            border-radius: 3px;
            min-height: 28px;
        }

        QScrollBar::handle:vertical:hover {
            background: {{scrollHandleHover}};
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: none;
            height: 0;
        }

        QScrollBar:horizontal {
            background: transparent;
            height: 10px;
            margin: 2px 2px 2px 2px;
        }

        QScrollBar::handle:horizontal {
            background: {{scrollHandle}};
            border-radius: 3px;
            min-width: 28px;
        }

        QScrollBar::handle:horizontal:hover {
            background: {{scrollHandleHover}};
        }

        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal,
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
            background: none;
            width: 0;
        }

        QMessageBox {
            background: {{cardBg}};
            color: {{textPrimary}};
        }
    )";

    qss.replace("{{windowBg}}", c.windowBg)
       .replace("{{sidebarBg}}", c.sidebarBg)
       .replace("{{headerBg}}", c.headerBg)
       .replace("{{cardBg}}", c.cardBg)
       .replace("{{controlBg}}", c.controlBg)
       .replace("{{controlHoverBg}}", c.controlHoverBg)
       .replace("{{controlPressedBg}}", c.controlPressedBg)
       .replace("{{tableAltBg}}", c.tableAltBg)
       .replace("{{tableHeaderBg}}", c.tableHeaderBg)
       .replace("{{gridLine}}", c.gridLine)
       .replace("{{scrollHandle}}", c.scrollHandle)
       .replace("{{scrollHandleHover}}", c.scrollHandleHover)
       .replace("{{textPrimary}}", c.textPrimary)
       .replace("{{textSecondary}}", c.textSecondary)
       .replace("{{textOnAccent}}", c.textOnAccent)
       .replace("{{accentBlue}}", c.accentBlue)
       .replace("{{accentBlueHover}}", c.accentBlueHover)
       .replace("{{accentBluePressed}}", c.accentBluePressed)
       .replace("{{accentRed}}", c.accentRed)
       .replace("{{accentRedHover}}", c.accentRedHover)
       .replace("{{accentRedPressed}}", c.accentRedPressed)
       .replace("{{selectionBg}}", c.selectionBg)
       .replace("{{selectionText}}", c.selectionText)
       .replace("{{iconTheme}}", iconTheme);

    return qss;
}
