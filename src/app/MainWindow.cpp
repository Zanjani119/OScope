#include "MainWindow.h"

#include <QApplication>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QButtonGroup>
#include <QTimer>
#include <QStringList>
#include <QSettings>
#include <QPixmap>
#include <QPainter>
#include <QIcon>

#include <memory>

#include "../ui/Theme.h"
#include "../ui/OverviewPage.h"
#include "../ui/ProcessesPage.h"
#include "../monitoring/ProcessMonitor.h"
#include "../monitoring/SystemMonitor.h"
#include "../ui/PerformancePage.h"
#include "../platform/MacOSSystemInfoProvider.h"
#include "../platform/MacOSProcessProvider.h"
#include "../ui/SchedulerPage.h"
#include "../ui/memory/PageReplacementWidget.h"
#include "../ui/SystemInformationPage.h"
#include "../ui/SettingsPage.h"

static QIcon createNavIcon(int index, const QColor &color)
{
    QPixmap pix(16, 16);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    switch (index)
    {
        case 0: // Overview: 2x2 grid
            p.drawRect(2, 2, 5, 5);
            p.drawRect(9, 2, 5, 5);
            p.drawRect(2, 9, 5, 5);
            p.drawRect(9, 9, 5, 5);
            break;
        case 1: // Processes: list lines
            p.drawLine(2, 4, 14, 4);
            p.drawLine(2, 8, 14, 8);
            p.drawLine(2, 12, 11, 12);
            break;
        case 2: // Performance: pulse waveform
            p.drawLine(1, 9, 4, 9);
            p.drawLine(4, 9, 6, 3);
            p.drawLine(6, 3, 9, 13);
            p.drawLine(9, 13, 11, 7);
            p.drawLine(11, 7, 15, 7);
            break;
        case 3: // CPU Scheduler: timeline bars
            p.drawRect(2, 3, 6, 3);
            p.drawRect(6, 7, 8, 3);
            p.drawRect(3, 11, 7, 3);
            break;
        case 4: // Memory Lab: stacked blocks
            p.drawRect(2, 2, 12, 4);
            p.drawRect(2, 10, 12, 4);
            p.drawLine(6, 6, 6, 10);
            p.drawLine(10, 6, 10, 10);
            break;
        case 5: // System Information: info circle
            p.drawEllipse(2, 2, 12, 12);
            p.drawLine(8, 7, 8, 11);
            p.drawPoint(8, 5);
            break;
        case 6: // Settings: sliders
            p.drawLine(2, 5, 14, 5);
            p.drawLine(2, 11, 14, 11);
            p.setBrush(color);
            p.drawEllipse(QPoint(6, 5), 2, 2);
            p.drawEllipse(QPoint(10, 11), 2, 2);
            break;
        default:
            break;
    }

    return QIcon(pix);
}

static QIcon createThemeIcon(bool isDark, const QColor &color)
{
    QPixmap pix(16, 16);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);

    if (isDark)
    {
        // Sun icon (click to switch to light)
        p.drawEllipse(QPointF(8, 8), 3.2, 3.2);
        p.drawLine(QPointF(8.0, 1.5), QPointF(8.0, 3.0));
        p.drawLine(QPointF(8.0, 13.0), QPointF(8.0, 14.5));
        p.drawLine(QPointF(1.5, 8.0), QPointF(3.0, 8.0));
        p.drawLine(QPointF(13.0, 8.0), QPointF(14.5, 8.0));
        p.drawLine(QPointF(3.4, 3.4), QPointF(4.5, 4.5));
        p.drawLine(QPointF(11.5, 11.5), QPointF(12.6, 12.6));
        p.drawLine(QPointF(3.4, 12.6), QPointF(4.5, 11.5));
        p.drawLine(QPointF(11.5, 4.5), QPointF(12.6, 3.4));
    }
    else
    {
        // Crescent moon icon (click to switch to dark)
        p.drawArc(3, 2, 11, 12, 60 * 16, 220 * 16);
        p.drawArc(6, 3, 8, 10, 85 * 16, 175 * 16);
    }

    return QIcon(pix);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      overviewPage(nullptr),
      processesPage(nullptr),
      performancePage(nullptr),
      systemMonitor(nullptr),
      refreshTimer(nullptr),
      schedulerPage(nullptr),
      pageReplacementWidget(nullptr),
      settingsPage(nullptr),
      headerTitle(nullptr),
      themeButton(nullptr),
      processMonitor(std::make_unique<MacOSProcessProvider>()),
      navigationGroup(nullptr)
{
    setWindowTitle("OScope");
    resize(1280, 820);

    QWidget *central = new QWidget(this);

    QHBoxLayout *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // Sidebar
    QFrame *sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(216);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(14, 20, 14, 16);
    sidebarLayout->setSpacing(4);

    QLabel *logo = new QLabel("OScope");
    logo->setObjectName("logo");
    logo->setContentsMargins(10, 0, 0, 16);

    sidebarLayout->addWidget(logo);

    // Pages
    QStackedWidget *pages = new QStackedWidget;

    overviewPage = new OverviewPage;
    pages->addWidget(overviewPage);

    processesPage = new ProcessesPage;
    pages->addWidget(processesPage);

    performancePage = new PerformancePage;
    pages->addWidget(performancePage);

    schedulerPage = new SchedulerPage();
    pages->addWidget(schedulerPage);

    pageReplacementWidget = new PageReplacementWidget();
    pages->addWidget(pageReplacementWidget);

    pages->addWidget(new SystemInformationPage);

    settingsPage = new SettingsPage(this);
    pages->addWidget(settingsPage);

    // Navigation
    const QStringList navigation = {
        "Overview",
        "Processes",
        "Performance",
        "CPU Scheduler",
        "Memory Lab",
        "System Information",
        "Settings"
    };

    navigationGroup = new QButtonGroup(this);
    navigationGroup->setExclusive(true);

    for (int i = 0; i < navigation.size(); ++i)
    {
        QPushButton *button = new QPushButton(navigation[i]);
        button->setObjectName("navButton");
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        button->setIconSize(QSize(16, 16));

        sidebarLayout->addWidget(button);
        navigationGroup->addButton(button, i);
        navButtons.append(button);

        connect(button, &QPushButton::clicked, this, [this, pages, navigation, i]()
        {
            pages->setCurrentIndex(i);
            headerTitle->setText(navigation[i]);
            updateNavIcons();
        });
    }

    navigationGroup->button(0)->setChecked(true);

    sidebarLayout->addStretch();

    QLabel *version = new QLabel(QString("Version %1").arg(OSCOPE_VERSION));
    version->setObjectName("versionLabel");
    version->setContentsMargins(10, 0, 0, 0);
    sidebarLayout->addWidget(version);

    // Main area
    QWidget *mainArea = new QWidget;
    mainArea->setObjectName("mainArea");

    QVBoxLayout *mainLayout = new QVBoxLayout(mainArea);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Header
    QFrame *header = new QFrame;
    header->setObjectName("header");
    header->setFixedHeight(56);

    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24, 0, 24, 0);

    headerTitle = new QLabel("Overview");
    headerTitle->setObjectName("headerTitle");

    themeButton = new QPushButton;
    themeButton->setObjectName("themeToggleButton");
    themeButton->setCursor(Qt::PointingHandCursor);
    themeButton->setIconSize(QSize(15, 15));

    connect(themeButton, &QPushButton::clicked, this, []()
    {
        ThemeManager::instance().toggleTheme();
    });

    headerLayout->addWidget(headerTitle);
    headerLayout->addStretch();
    headerLayout->addWidget(themeButton);

    mainLayout->addWidget(header);
    mainLayout->addWidget(pages, 1);

    root->addWidget(sidebar);
    root->addWidget(mainArea, 1);

    setCentralWidget(central);

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, [this]() { applyTheme(); });
    applyTheme();

    // System monitoring
    systemMonitor = new SystemMonitor(
        std::make_unique<MacOSSystemInfoProvider>(),
        this
    );

    refreshTimer = new QTimer(this);

    QSettings settings("OScope", "OScope");
    int savedInterval = settings.value("monitoring/refreshInterval", 1000).toInt();
    refreshTimer->setInterval(savedInterval);

    connect(settingsPage, &SettingsPage::refreshIntervalChanged,
            this, [this](int interval)
    {
        refreshTimer->setInterval(interval);
    });

    connect(settingsPage, &SettingsPage::monitoringToggled,
            this, [this](bool enabled)
    {
        if (enabled)
        {
            systemMonitor->refresh();
            refreshTimer->start();
        }
        else
        {
            refreshTimer->stop();
        }
    });

    connect(refreshTimer, &QTimer::timeout,
            systemMonitor, &SystemMonitor::refresh);

    connect(refreshTimer, &QTimer::timeout, this, [this]()
    {
        std::vector<ProcessInfo> processes = processMonitor.refreshProcesses();
        processesPage->updateProcesses(processes);
        overviewPage->updateProcesses(processes);
    });

    connect(systemMonitor, &SystemMonitor::statsUpdated,
            overviewPage, &OverviewPage::updateStats);

    connect(systemMonitor, &SystemMonitor::statsUpdated,
            performancePage, &PerformancePage::updateStats);

    systemMonitor->refresh();
    std::vector<ProcessInfo> initialProcesses = processMonitor.refreshProcesses();
    processesPage->updateProcesses(initialProcesses);
    overviewPage->updateProcesses(initialProcesses);
    refreshTimer->start();
}

void MainWindow::applyTheme()
{
    qApp->setStyleSheet(ThemeManager::instance().buildStyleSheet());

    const ThemeColors &c = ThemeManager::instance().colors();
    bool dark = ThemeManager::instance().isDark();

    themeButton->setText(dark ? "Light theme" : "Dark theme");
    themeButton->setIcon(createThemeIcon(dark, QColor(c.textPrimary)));

    updateNavIcons();
}

void MainWindow::updateNavIcons()
{
    const ThemeColors &c = ThemeManager::instance().colors();
    for (int i = 0; i < navButtons.size(); ++i)
    {
        QColor iconColor = navButtons[i]->isChecked()
            ? QColor(c.textOnAccent)
            : QColor(c.textSecondary);
        navButtons[i]->setIcon(createNavIcon(i, iconColor));
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
