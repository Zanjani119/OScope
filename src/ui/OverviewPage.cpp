#include "OverviewPage.h"
#include "TelemetryGraph.h"

#include <QLabel>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <algorithm>

OverviewPage::OverviewPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(18);

    // Top metric cards
    QGridLayout *metrics = new QGridLayout;
    metrics->setSpacing(14);

    // CPU card
    {
        QFrame *card = new QFrame;
        card->setObjectName("metricCard");

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(18, 16, 18, 16);
        cardLayout->setSpacing(8);

        QLabel *title = new QLabel("CPU");
        title->setObjectName("cardTitle");

        cpuValue = new QLabel("0.0%");
        cpuValue->setObjectName("metricValue");

        cpuDetail = new QLabel("User 0.0% · System 0.0%");
        cpuDetail->setObjectName("mutedText");

        cpuSparkline = new TelemetryGraph(TelemetryGraph::Mode::Compact,
                                          TelemetryGraph::ScaleMode::Percentage);
        cpuSparkline->setUseSubCardBackground(true);
        cpuSparkline->setCapacity(maxSamples);

        cardLayout->addWidget(title);
        cardLayout->addWidget(cpuValue);
        cardLayout->addWidget(cpuDetail);
        cardLayout->addSpacing(4);
        cardLayout->addWidget(cpuSparkline);

        metrics->addWidget(card, 0, 0);
    }

    // Memory card
    {
        QFrame *card = new QFrame;
        card->setObjectName("metricCard");

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(18, 16, 18, 16);
        cardLayout->setSpacing(8);

        QLabel *title = new QLabel("Memory");
        title->setObjectName("cardTitle");

        memoryValue = new QLabel("0.0%");
        memoryValue->setObjectName("metricValue");

        memoryDetail = new QLabel("0.0 of 0.0 GB used");
        memoryDetail->setObjectName("mutedText");

        memorySparkline = new TelemetryGraph(TelemetryGraph::Mode::Compact,
                                             TelemetryGraph::ScaleMode::Percentage);
        memorySparkline->setUseSubCardBackground(true);
        memorySparkline->setCapacity(maxSamples);

        cardLayout->addWidget(title);
        cardLayout->addWidget(memoryValue);
        cardLayout->addWidget(memoryDetail);
        cardLayout->addSpacing(4);
        cardLayout->addWidget(memorySparkline);

        metrics->addWidget(card, 0, 1);
    }

    // Disk card
    {
        QFrame *card = new QFrame;
        card->setObjectName("metricCard");

        QHBoxLayout *cardRow = new QHBoxLayout(card);
        cardRow->setContentsMargins(18, 16, 18, 16);
        cardRow->setSpacing(12);

        QVBoxLayout *infoCol = new QVBoxLayout;
        infoCol->setSpacing(8);

        QLabel *title = new QLabel("Disk");
        title->setObjectName("cardTitle");

        diskValue = new QLabel("0.0%");
        diskValue->setObjectName("metricValue");

        diskDetail = new QLabel("0.0 of 0.0 GB used");
        diskDetail->setObjectName("mutedText");

        infoCol->addWidget(title);
        infoCol->addWidget(diskValue);
        infoCol->addWidget(diskDetail);
        infoCol->addStretch();

        diskRing = new StorageRingChart;
        diskRing->setCompact(true);

        cardRow->addLayout(infoCol, 1);
        cardRow->addWidget(diskRing, 0, Qt::AlignVCenter);

        metrics->addWidget(card, 0, 2);
    }

    metrics->setColumnStretch(0, 1);
    metrics->setColumnStretch(1, 1);
    metrics->setColumnStretch(2, 1);

    layout->addLayout(metrics);

    // Live system activity graph
    QFrame *activityCard = new QFrame;
    activityCard->setObjectName("contentCard");

    QVBoxLayout *activityLayout = new QVBoxLayout(activityCard);
    activityLayout->setContentsMargins(18, 16, 18, 16);
    activityLayout->setSpacing(10);

    QLabel *activityTitle = new QLabel("Resource History");
    activityTitle->setObjectName("sectionTitle");

    activityGraph = new TelemetryGraph(TelemetryGraph::Mode::Detailed,
                                       TelemetryGraph::ScaleMode::Percentage);
    activityGraph->setCapacity(maxSamples);
    activityGraph->setTimeWindowSeconds(maxSamples);
    activityGraph->setMinimumHeight(210);

    activityLayout->addWidget(activityTitle);
    activityLayout->addWidget(activityGraph);

    layout->addWidget(activityCard, 1);

    // Top resource-consuming processes
    QFrame *processCard = new QFrame;
    processCard->setObjectName("contentCard");

    QVBoxLayout *processLayout = new QVBoxLayout(processCard);
    processLayout->setContentsMargins(18, 16, 18, 16);
    processLayout->setSpacing(12);

    QLabel *processTitle = new QLabel("Top Processes");
    processTitle->setObjectName("sectionTitle");
    processLayout->addWidget(processTitle);

    processTable = new QTableWidget(0, 4);
    processTable->setObjectName("processTable");
    processTable->setHorizontalHeaderLabels({"Process", "PID", "CPU", "Memory"});
    processTable->verticalHeader()->setVisible(false);
    processTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    processTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    processTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    processTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::NoSelection);
    processTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    processTable->setAlternatingRowColors(true);
    processTable->setShowGrid(false);
    processTable->verticalHeader()->setDefaultSectionSize(34);
    processTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    processTable->setFixedHeight(210);

    processLayout->addWidget(processTable);
    layout->addWidget(processCard);
}

void OverviewPage::updateStats(const SystemStats &stats)
{
    cpuValue->setText(QString::number(stats.cpuUsage, 'f', 1) + "%");
    cpuDetail->setText(
        QString("User %1% · System %2%")
            .arg(stats.userCpuUsage, 0, 'f', 1)
            .arg(stats.systemCpuUsage, 0, 'f', 1)
    );

    memoryValue->setText(QString::number(stats.memoryUsage, 'f', 1) + "%");
    memoryDetail->setText(
        QString("%1 of %2 GB used")
            .arg(stats.usedMemoryGB, 0, 'f', 1)
            .arg(stats.totalMemoryGB, 0, 'f', 1)
    );

    diskValue->setText(QString::number(stats.diskUsage, 'f', 1) + "%");
    diskDetail->setText(
        QString("%1 of %2 GB used")
            .arg(stats.usedDiskGB, 0, 'f', 0)
            .arg(stats.totalDiskGB, 0, 'f', 0)
    );
    diskRing->setUsage(stats.diskUsage, stats.usedDiskGB, stats.totalDiskGB);

    cpuHistory.append(stats.cpuUsage);
    memoryHistory.append(stats.memoryUsage);

    while (cpuHistory.size() > maxSamples)
        cpuHistory.removeFirst();
    while (memoryHistory.size() > maxSamples)
        memoryHistory.removeFirst();

    cpuSparkline->setSingleSeries("CPU", TelemetryGraph::AccentRole::Blue, cpuHistory);
    memorySparkline->setSingleSeries("Memory", TelemetryGraph::AccentRole::Green, memoryHistory);

    activityGraph->setSeries({
        {"CPU", TelemetryGraph::AccentRole::Blue, cpuHistory},
        {"Memory", TelemetryGraph::AccentRole::Green, memoryHistory}
    });
}

void OverviewPage::updateProcesses(const std::vector<ProcessInfo> &processes)
{
    std::vector<ProcessInfo> sorted = processes;
    const size_t count = std::min<size_t>(5, sorted.size());

    std::partial_sort(
        sorted.begin(),
        sorted.begin() + static_cast<std::ptrdiff_t>(count),
        sorted.end(),
        [](const ProcessInfo &a, const ProcessInfo &b) {
            if (a.cpuUsage != b.cpuUsage)
                return a.cpuUsage > b.cpuUsage;
            return a.memoryBytes > b.memoryBytes;
        }
    );

    processTable->setRowCount(static_cast<int>(count));

    for (size_t i = 0; i < count; ++i)
    {
        const ProcessInfo &p = sorted[i];
        int row = static_cast<int>(i);

        double memoryMB = static_cast<double>(p.memoryBytes) / (1024.0 * 1024.0);
        QString memStr = (memoryMB >= 1024.0)
            ? QString::number(memoryMB / 1024.0, 'f', 2) + " GB"
            : QString::number(memoryMB, 'f', 1) + " MB";

        auto *nameItem = new QTableWidgetItem(QString::fromStdString(p.name));
        auto *pidItem = new QTableWidgetItem(QString::number(p.pid));
        auto *cpuItem = new QTableWidgetItem(QString::number(p.cpuUsage, 'f', 1) + "%");
        auto *memItem = new QTableWidgetItem(memStr);

        pidItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        cpuItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        memItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        processTable->setItem(row, 0, nameItem);
        processTable->setItem(row, 1, pidItem);
        processTable->setItem(row, 2, cpuItem);
        processTable->setItem(row, 3, memItem);
    }
}
