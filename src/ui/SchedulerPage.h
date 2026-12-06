#ifndef SCHEDULERPAGE_H
#define SCHEDULERPAGE_H

#include <QWidget>
#include <vector>
#include "../scheduling/ScheduleResult.h"

class QComboBox;
class QSpinBox;
class QTableWidget;
class QLabel;
class GanttChartWidget;

class SchedulerPage : public QWidget
{
    Q_OBJECT

public:
    explicit SchedulerPage(QWidget *parent = nullptr);

private:
    QComboBox *algorithmSelector;
    QSpinBox *timeQuantum;

    QTableWidget *processTable;
    QTableWidget *metricsTable;

    GanttChartWidget *ganttChart;

    QLabel *waitingValue;
    QLabel *turnaroundValue;
    QLabel *responseValue;
    QLabel *utilizationValue;
    QLabel *statusLabel;

    void addProcess();
    void deleteProcess();
    void runScheduler();
};

#endif
