#ifndef OVERVIEWPAGE_H
#define OVERVIEWPAGE_H

#include <QWidget>
#include <QVector>
#include <vector>

#include "../monitoring/SystemStats.h"
#include "../monitoring/processes/ProcessInfo.h"

class QLabel;
class QTableWidget;
class TelemetryGraph;
class StorageRingChart;

class OverviewPage : public QWidget
{
    Q_OBJECT

public:
    explicit OverviewPage(QWidget *parent = nullptr);

public slots:
    void updateStats(const SystemStats &stats);
    void updateProcesses(const std::vector<ProcessInfo> &processes);

private:
    QLabel *cpuValue;
    QLabel *cpuDetail;
    TelemetryGraph *cpuSparkline;

    QLabel *memoryValue;
    QLabel *memoryDetail;
    TelemetryGraph *memorySparkline;

    QLabel *diskValue;
    QLabel *diskDetail;
    StorageRingChart *diskRing;

    TelemetryGraph *activityGraph;
    QTableWidget *processTable;

    QVector<double> cpuHistory;
    QVector<double> memoryHistory;
    static constexpr int maxSamples = 60;
};

#endif
