#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>

#include "../monitoring/ProcessMonitor.h"
#include "../ui/SchedulerPage.h"

class OverviewPage;
class ProcessesPage;
class PerformancePage;
class SystemMonitor;
class PageReplacementWidget;
class SettingsPage;
class QTimer;
class QLabel;
class QPushButton;
class QButtonGroup;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void applyTheme();
    void updateNavIcons();

    OverviewPage *overviewPage;
    ProcessesPage *processesPage;
    PerformancePage *performancePage;

    SystemMonitor *systemMonitor;
    ProcessMonitor processMonitor;

    QTimer *refreshTimer;

    SchedulerPage *schedulerPage;
    PageReplacementWidget *pageReplacementWidget;
    SettingsPage *settingsPage;

    QLabel *headerTitle;
    QPushButton *themeButton;
    QButtonGroup *navigationGroup;
    QList<QPushButton *> navButtons;
};

#endif
