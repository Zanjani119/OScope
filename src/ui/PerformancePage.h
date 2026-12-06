#ifndef PERFORMANCEPAGE_H
#define PERFORMANCEPAGE_H

#include <QWidget>
#include <QVector>

#include "../monitoring/SystemStats.h"

class QLabel;
class QTabWidget;
class QComboBox;
class QPushButton;
class QGridLayout;
class TelemetryGraph;
class StorageRingChart;

class PerformancePage : public QWidget
{
    Q_OBJECT

public:
    explicit PerformancePage(QWidget *parent = nullptr);

public slots:
    void updateStats(const SystemStats &stats);

private:
    struct CoreTile
    {
        QLabel *nameLabel = nullptr;
        QLabel *valueLabel = nullptr;
        TelemetryGraph *graph = nullptr;
    };

    void setupUI();
    QWidget *createCpuTab();
    QWidget *createMemoryTab();
    QWidget *createDiskTab();
    QWidget *createNetworkTab();

    void updateCpuTab(const SystemStats &stats);
    void updateMemoryTab(const SystemStats &stats);
    void updateDiskTab(const SystemStats &stats);
    void updateNetworkTab(const SystemStats &stats);
    void updateHistory();
    void rebuildCoreTiles(int cores);

    QString formatSpeed(double mbps) const;

    QTabWidget *tabs;
    QComboBox *timeRange;
    QPushButton *pauseButton;

    QLabel *cpuValue;
    QLabel *cpuUser;
    QLabel *cpuSystem;
    QLabel *cpuIdle;
    QLabel *coreCount;
    QGridLayout *coreGrid;
    QWidget *coreContainer;
    QVector<CoreTile> coreTiles;
    QVector<QVector<double>> perCoreHistory;
    TelemetryGraph *cpuGraph;

    QLabel *memoryValue;
    QLabel *memoryDetails;
    QLabel *freeMemory;
    QLabel *compressedMemory;
    QLabel *pageFaults;
    TelemetryGraph *memoryGraph;

    QLabel *diskValue;
    QLabel *diskDetails;
    QLabel *diskFree;
    QLabel *diskUsed;
    QLabel *diskTotal;
    StorageRingChart *diskRing;
    TelemetryGraph *diskGraph;

    QLabel *downloadValue;
    QLabel *uploadValue;
    QLabel *packetsReceived;
    QLabel *packetsSent;
    QLabel *networkErrors;
    TelemetryGraph *networkGraph;

    QVector<double> cpuHistory;
    QVector<double> systemCpuHistory;
    QVector<double> memoryHistory;
    QVector<double> diskHistory;
    QVector<double> downloadHistory;
    QVector<double> uploadHistory;

    bool paused = false;
    int historyLimit = 60;
};

#endif
