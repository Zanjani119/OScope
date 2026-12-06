#include "PerformancePage.h"
#include "TelemetryGraph.h"

#include <QTabWidget>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <algorithm>

static QFrame *createCard(QWidget *parent = nullptr)
{
    QFrame *card = new QFrame(parent);
    card->setObjectName("card");
    return card;
}

static QLabel *createHeading(const QString &text)
{
    QLabel *label = new QLabel(text);
    label->setObjectName("sectionTitle");
    return label;
}

static QLabel *createCardTitle(const QString &text)
{
    QLabel *label = new QLabel(text);
    label->setObjectName("cardTitle");
    return label;
}

static QLabel *createValueLabel(const QString &text = "0")
{
    QLabel *label = new QLabel(text);
    label->setObjectName("metricValue");
    return label;
}

static QLabel *createDetailLabel(const QString &text = "")
{
    QLabel *label = new QLabel(text);
    label->setObjectName("mutedText");
    return label;
}

static QWidget *createMetricCard(
    const QString &title,
    QLabel *&value,
    QLabel *&details,
    QWidget *parent = nullptr)
{
    QFrame *card = createCard(parent);

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(6);

    layout->addWidget(createCardTitle(title));

    value = createValueLabel();
    details = createDetailLabel();

    layout->addWidget(value);
    layout->addWidget(details);
    layout->addStretch();

    return card;
}

PerformancePage::PerformancePage(QWidget *parent)
    : QWidget(parent),
      tabs(nullptr),
      timeRange(nullptr),
      pauseButton(nullptr),
      cpuValue(nullptr),
      cpuUser(nullptr),
      cpuSystem(nullptr),
      cpuIdle(nullptr),
      coreCount(nullptr),
      coreGrid(nullptr),
      coreContainer(nullptr),
      cpuGraph(nullptr),
      memoryValue(nullptr),
      memoryDetails(nullptr),
      freeMemory(nullptr),
      compressedMemory(nullptr),
      pageFaults(nullptr),
      memoryGraph(nullptr),
      diskValue(nullptr),
      diskDetails(nullptr),
      diskFree(nullptr),
      diskUsed(nullptr),
      diskTotal(nullptr),
      diskRing(nullptr),
      diskGraph(nullptr),
      downloadValue(nullptr),
      uploadValue(nullptr),
      packetsReceived(nullptr),
      packetsSent(nullptr),
      networkErrors(nullptr),
      networkGraph(nullptr)
{
    setObjectName("pageRoot");
    setupUI();
}

void PerformancePage::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 18, 24, 20);
    mainLayout->setSpacing(14);

    // Controls bar
    QHBoxLayout *controlsBar = new QHBoxLayout;
    controlsBar->setSpacing(10);

    tabs = new QTabWidget;
    tabs->addTab(createCpuTab(), "CPU");
    tabs->addTab(createMemoryTab(), "Memory");
    tabs->addTab(createDiskTab(), "Disk");
    tabs->addTab(createNetworkTab(), "Network");

    timeRange = new QComboBox;
    timeRange->addItems({"1 minute", "5 minutes", "15 minutes", "1 hour"});
    timeRange->setCurrentIndex(0);

    pauseButton = new QPushButton("Pause");
    pauseButton->setCursor(Qt::PointingHandCursor);

    controlsBar->addWidget(createDetailLabel("Window"));
    controlsBar->addWidget(timeRange);
    controlsBar->addStretch();
    controlsBar->addWidget(pauseButton);

    mainLayout->addLayout(controlsBar);
    mainLayout->addWidget(tabs, 1);

    connect(pauseButton, &QPushButton::clicked, this, [this]()
    {
        paused = !paused;
        pauseButton->setText(paused ? "Resume" : "Pause");
    });

    connect(timeRange,
            &QComboBox::currentIndexChanged,
            this,
            [this](int index)
    {
        const int limits[] = {60, 300, 900, 3600};
        historyLimit = limits[index];
        updateHistory();
    });
}

QWidget *PerformancePage::createCpuTab()
{
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    QWidget *page = new QWidget;
    page->setObjectName("scrollContent");

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 14, 12, 8);
    layout->setSpacing(14);

    // Top summary row
    QHBoxLayout *topCards = new QHBoxLayout;
    topCards->setSpacing(14);

    QFrame *totalCard = createCard();
    QVBoxLayout *totalLayout = new QVBoxLayout(totalCard);
    totalLayout->setContentsMargins(18, 16, 18, 16);
    totalLayout->setSpacing(6);
    totalLayout->addWidget(createCardTitle("Total Utilization"));
    cpuValue = createValueLabel("0.0%");
    totalLayout->addWidget(cpuValue);
    totalLayout->addStretch();
    topCards->addWidget(totalCard, 1);

    QFrame *breakdown = createCard();
    QVBoxLayout *breakdownLayout = new QVBoxLayout(breakdown);
    breakdownLayout->setContentsMargins(18, 16, 18, 16);
    breakdownLayout->setSpacing(6);
    breakdownLayout->addWidget(createCardTitle("Breakdown"));

    cpuUser = createDetailLabel("User: 0.0%");
    cpuSystem = createDetailLabel("System: 0.0%");
    cpuIdle = createDetailLabel("Idle: 0.0%");

    breakdownLayout->addWidget(cpuUser);
    breakdownLayout->addWidget(cpuSystem);
    breakdownLayout->addWidget(cpuIdle);
    breakdownLayout->addStretch();
    topCards->addWidget(breakdown, 1);

    layout->addLayout(topCards);

    // Main CPU history graph
    QFrame *graphCard = createCard();
    QVBoxLayout *graphLayout = new QVBoxLayout(graphCard);
    graphLayout->setContentsMargins(18, 16, 18, 16);
    graphLayout->setSpacing(10);

    graphLayout->addWidget(createHeading("CPU Usage History"));

    cpuGraph = new TelemetryGraph(TelemetryGraph::Mode::Detailed,
                                  TelemetryGraph::ScaleMode::Percentage);
    cpuGraph->setCapacity(historyLimit);
    cpuGraph->setTimeWindowSeconds(historyLimit);
    graphLayout->addWidget(cpuGraph);

    layout->addWidget(graphCard);

    // Per-core graphs
    QFrame *coresCard = createCard();
    QVBoxLayout *coresLayout = new QVBoxLayout(coresCard);
    coresLayout->setContentsMargins(18, 16, 18, 16);
    coresLayout->setSpacing(12);

    QHBoxLayout *coresHeader = new QHBoxLayout;
    coresHeader->addWidget(createHeading("Per-Core Usage"));
    coresHeader->addStretch();

    coreCount = createDetailLabel("0 cores");
    coresHeader->addWidget(coreCount);
    coresLayout->addLayout(coresHeader);

    coreContainer = new QWidget;
    coreGrid = new QGridLayout(coreContainer);
    coreGrid->setContentsMargins(0, 0, 0, 0);
    coreGrid->setSpacing(12);

    coresLayout->addWidget(coreContainer);
    layout->addWidget(coresCard);
    layout->addStretch();

    scroll->setWidget(page);
    return scroll;
}

QWidget *PerformancePage::createMemoryTab()
{
    QWidget *page = new QWidget;
    page->setObjectName("scrollContent");

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 14, 0, 0);
    layout->setSpacing(14);

    QHBoxLayout *cards = new QHBoxLayout;
    cards->setSpacing(14);

    cards->addWidget(createMetricCard("Memory Usage", memoryValue, memoryDetails), 1);

    QFrame *detailsCard = createCard();
    QVBoxLayout *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(18, 16, 18, 16);
    detailsLayout->setSpacing(6);

    detailsLayout->addWidget(createCardTitle("Details"));

    freeMemory = createDetailLabel("Free: 0.00 GB");
    compressedMemory = createDetailLabel("Compressed: 0.00 GB");
    pageFaults = createDetailLabel("Page faults: 0 / sec");

    detailsLayout->addWidget(freeMemory);
    detailsLayout->addWidget(compressedMemory);
    detailsLayout->addWidget(pageFaults);
    detailsLayout->addStretch();

    cards->addWidget(detailsCard, 1);
    layout->addLayout(cards);

    QFrame *graphCard = createCard();
    QVBoxLayout *graphLayout = new QVBoxLayout(graphCard);
    graphLayout->setContentsMargins(18, 16, 18, 16);
    graphLayout->setSpacing(10);

    graphLayout->addWidget(createHeading("Memory Usage History"));

    memoryGraph = new TelemetryGraph(TelemetryGraph::Mode::Detailed,
                                     TelemetryGraph::ScaleMode::Percentage);
    memoryGraph->setCapacity(historyLimit);
    memoryGraph->setTimeWindowSeconds(historyLimit);
    graphLayout->addWidget(memoryGraph);

    layout->addWidget(graphCard, 1);

    return page;
}

QWidget *PerformancePage::createDiskTab()
{
    QWidget *page = new QWidget;
    page->setObjectName("scrollContent");

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 14, 0, 0);
    layout->setSpacing(14);

    QHBoxLayout *cards = new QHBoxLayout;
    cards->setSpacing(14);

    cards->addWidget(createMetricCard("Disk Usage", diskValue, diskDetails), 1);

    QFrame *detailsCard = createCard();
    QVBoxLayout *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(18, 16, 18, 16);
    detailsLayout->setSpacing(6);

    detailsLayout->addWidget(createCardTitle("Volume Summary"));

    diskFree = createDetailLabel("Available: 0.00 GB");
    diskUsed = createDetailLabel("Used: 0.00 GB");
    diskTotal = createDetailLabel("Total: 0.00 GB");

    detailsLayout->addWidget(diskFree);
    detailsLayout->addWidget(diskUsed);
    detailsLayout->addWidget(diskTotal);
    detailsLayout->addStretch();

    cards->addWidget(detailsCard, 1);
    layout->addLayout(cards);

    QHBoxLayout *chartsRow = new QHBoxLayout;
    chartsRow->setSpacing(14);

    QFrame *ringCard = createCard();
    QVBoxLayout *ringLayout = new QVBoxLayout(ringCard);
    ringLayout->setContentsMargins(18, 16, 18, 16);
    ringLayout->setSpacing(10);
    ringLayout->addWidget(createHeading("Volume Capacity"));

    diskRing = new StorageRingChart;
    diskRing->setCompact(false);
    ringLayout->addWidget(diskRing, 1);

    chartsRow->addWidget(ringCard, 1);

    QFrame *graphCard = createCard();
    QVBoxLayout *graphLayout = new QVBoxLayout(graphCard);
    graphLayout->setContentsMargins(18, 16, 18, 16);
    graphLayout->setSpacing(10);
    graphLayout->addWidget(createHeading("Disk Usage History"));

    diskGraph = new TelemetryGraph(TelemetryGraph::Mode::Detailed,
                                   TelemetryGraph::ScaleMode::Percentage);
    diskGraph->setCapacity(historyLimit);
    diskGraph->setTimeWindowSeconds(historyLimit);
    graphLayout->addWidget(diskGraph, 1);

    chartsRow->addWidget(graphCard, 2);

    layout->addLayout(chartsRow, 1);

    return page;
}

QWidget *PerformancePage::createNetworkTab()
{
    QWidget *page = new QWidget;
    page->setObjectName("scrollContent");

    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 14, 0, 0);
    layout->setSpacing(14);

    QHBoxLayout *cards = new QHBoxLayout;
    cards->setSpacing(14);

    QFrame *dlCard = createCard();
    QVBoxLayout *dlLayout = new QVBoxLayout(dlCard);
    dlLayout->setContentsMargins(18, 16, 18, 16);
    dlLayout->setSpacing(6);
    dlLayout->addWidget(createCardTitle("Download Speed"));
    downloadValue = createValueLabel("0.0 KB/s");
    dlLayout->addWidget(downloadValue);
    dlLayout->addStretch();
    cards->addWidget(dlCard, 1);

    QFrame *ulCard = createCard();
    QVBoxLayout *ulLayout = new QVBoxLayout(ulCard);
    ulLayout->setContentsMargins(18, 16, 18, 16);
    ulLayout->setSpacing(6);
    ulLayout->addWidget(createCardTitle("Upload Speed"));
    uploadValue = createValueLabel("0.0 KB/s");
    ulLayout->addWidget(uploadValue);
    ulLayout->addStretch();
    cards->addWidget(ulCard, 1);

    QFrame *statsCard = createCard();
    QVBoxLayout *statsLayout = new QVBoxLayout(statsCard);
    statsLayout->setContentsMargins(18, 16, 18, 16);
    statsLayout->setSpacing(6);
    statsLayout->addWidget(createCardTitle("Interface Packets"));

    packetsReceived = createDetailLabel("Received: 0");
    packetsSent = createDetailLabel("Sent: 0");
    networkErrors = createDetailLabel("Errors: 0 · Dropped: 0");

    statsLayout->addWidget(packetsReceived);
    statsLayout->addWidget(packetsSent);
    statsLayout->addWidget(networkErrors);
    statsLayout->addStretch();
    cards->addWidget(statsCard, 1);

    layout->addLayout(cards);

    QFrame *graphCard = createCard();
    QVBoxLayout *graphLayout = new QVBoxLayout(graphCard);
    graphLayout->setContentsMargins(18, 16, 18, 16);
    graphLayout->setSpacing(10);

    graphLayout->addWidget(createHeading("Network Throughput"));

    networkGraph = new TelemetryGraph(TelemetryGraph::Mode::Detailed,
                                      TelemetryGraph::ScaleMode::ThroughputMBps);
    networkGraph->setCapacity(historyLimit);
    networkGraph->setTimeWindowSeconds(historyLimit);
    graphLayout->addWidget(networkGraph);

    layout->addWidget(graphCard, 1);

    return page;
}

void PerformancePage::rebuildCoreTiles(int cores)
{
    while (QLayoutItem *item = coreGrid->takeAt(0))
    {
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }

    coreTiles.clear();
    perCoreHistory.resize(cores);

    for (int i = 0; i < cores; ++i)
    {
        QFrame *coreCard = new QFrame;
        coreCard->setObjectName("subCard");

        QVBoxLayout *coreLayout = new QVBoxLayout(coreCard);
        coreLayout->setContentsMargins(12, 10, 12, 10);
        coreLayout->setSpacing(6);

        QHBoxLayout *headerRow = new QHBoxLayout;
        QLabel *name = createDetailLabel("Core " + QString::number(i + 1));
        QLabel *pct = new QLabel("0.0%");
        pct->setObjectName("infoValue");

        headerRow->addWidget(name);
        headerRow->addStretch();
        headerRow->addWidget(pct);

        TelemetryGraph *graph = new TelemetryGraph(TelemetryGraph::Mode::Compact,
                                                   TelemetryGraph::ScaleMode::Percentage);
        graph->setUseSubCardBackground(false);
        graph->setCapacity(60);

        coreLayout->addLayout(headerRow);
        coreLayout->addWidget(graph);

        coreGrid->addWidget(coreCard, i / 4, i % 4);
        coreTiles.append({name, pct, graph});
    }
}

void PerformancePage::updateStats(const SystemStats &stats)
{
    if (!paused)
    {
        cpuHistory.append(stats.cpuUsage);
        systemCpuHistory.append(stats.systemCpuUsage);
        memoryHistory.append(stats.memoryUsage);
        diskHistory.append(stats.diskUsage);
        downloadHistory.append(stats.downloadSpeedMBps);
        uploadHistory.append(stats.uploadSpeedMBps);

        int cores = static_cast<int>(stats.perCoreUsage.size());
        if (perCoreHistory.size() != cores)
            rebuildCoreTiles(cores);

        for (int i = 0; i < cores; ++i)
        {
            perCoreHistory[i].append(stats.perCoreUsage[i]);
            while (perCoreHistory[i].size() > 60)
                perCoreHistory[i].removeFirst();
        }
    }

    updateCpuTab(stats);
    updateMemoryTab(stats);
    updateDiskTab(stats);
    updateNetworkTab(stats);

    if (!paused)
        updateHistory();
}

void PerformancePage::updateCpuTab(const SystemStats &stats)
{
    cpuValue->setText(QString::number(stats.cpuUsage, 'f', 1) + "%");
    cpuUser->setText("User: " + QString::number(stats.userCpuUsage, 'f', 1) + "%");
    cpuSystem->setText("System: " + QString::number(stats.systemCpuUsage, 'f', 1) + "%");
    cpuIdle->setText("Idle: " + QString::number(stats.idleCpuUsage, 'f', 1) + "%");

    int cores = static_cast<int>(stats.perCoreUsage.size());
    coreCount->setText(QString::number(cores) + " cores");

    if (coreTiles.size() != cores)
        rebuildCoreTiles(cores);

    for (int i = 0; i < cores; ++i)
    {
        coreTiles[i].valueLabel->setText(
            QString::number(stats.perCoreUsage[i], 'f', 1) + "%"
        );
        coreTiles[i].graph->setSingleSeries(
            "Core",
            TelemetryGraph::AccentRole::Blue,
            perCoreHistory[i]
        );
    }
}

void PerformancePage::updateMemoryTab(const SystemStats &stats)
{
    memoryValue->setText(QString::number(stats.memoryUsage, 'f', 1) + "%");
    memoryDetails->setText(
        QString::number(stats.usedMemoryGB, 'f', 2)
        + " of "
        + QString::number(stats.totalMemoryGB, 'f', 2)
        + " GB used"
    );

    freeMemory->setText("Free: " + QString::number(stats.freeMemoryGB, 'f', 2) + " GB");
    compressedMemory->setText("Compressed: " + QString::number(stats.compressedMemoryGB, 'f', 2) + " GB");
    pageFaults->setText("Page faults: " + QString::number(stats.pageFaultsPerSecond, 'f', 0) + " / sec");
}

void PerformancePage::updateDiskTab(const SystemStats &stats)
{
    diskValue->setText(QString::number(stats.diskUsage, 'f', 1) + "%");
    diskDetails->setText(
        QString::number(stats.usedDiskGB, 'f', 1)
        + " of "
        + QString::number(stats.totalDiskGB, 'f', 1)
        + " GB used"
    );

    double freeGB = std::max(0.0, stats.totalDiskGB - stats.usedDiskGB);
    diskFree->setText("Available: " + QString::number(freeGB, 'f', 1) + " GB");
    diskUsed->setText("Used: " + QString::number(stats.usedDiskGB, 'f', 1) + " GB");
    diskTotal->setText("Total: " + QString::number(stats.totalDiskGB, 'f', 1) + " GB");

    diskRing->setUsage(stats.diskUsage, stats.usedDiskGB, stats.totalDiskGB);
}

QString PerformancePage::formatSpeed(double mbps) const
{
    if (mbps < 1.0)
        return QString::number(mbps * 1024.0, 'f', 1) + " KB/s";
    return QString::number(mbps, 'f', 2) + " MB/s";
}

void PerformancePage::updateNetworkTab(const SystemStats &stats)
{
    downloadValue->setText(formatSpeed(stats.downloadSpeedMBps));
    uploadValue->setText(formatSpeed(stats.uploadSpeedMBps));

    packetsReceived->setText("Received: " + QString::number(stats.packetsReceived));
    packetsSent->setText("Sent: " + QString::number(stats.packetsSent));

    std::uint64_t totalErrors = stats.receiveErrors + stats.transmitErrors;
    networkErrors->setText(
        "Errors: " + QString::number(totalErrors)
        + " · Dropped: " + QString::number(stats.droppedPackets)
    );
}

void PerformancePage::updateHistory()
{
    auto trim = [this](QVector<double> &values)
    {
        while (values.size() > historyLimit)
            values.removeFirst();
    };

    trim(cpuHistory);
    trim(systemCpuHistory);
    trim(memoryHistory);
    trim(diskHistory);
    trim(downloadHistory);
    trim(uploadHistory);

    if (cpuGraph)
    {
        cpuGraph->setCapacity(historyLimit);
        cpuGraph->setTimeWindowSeconds(historyLimit);
        cpuGraph->setSeries({
            {"Total", TelemetryGraph::AccentRole::Blue, cpuHistory},
            {"System", TelemetryGraph::AccentRole::Amber, systemCpuHistory}
        });
    }

    if (memoryGraph)
    {
        memoryGraph->setCapacity(historyLimit);
        memoryGraph->setTimeWindowSeconds(historyLimit);
        memoryGraph->setSingleSeries("Memory", TelemetryGraph::AccentRole::Green, memoryHistory);
    }

    if (diskGraph)
    {
        diskGraph->setCapacity(historyLimit);
        diskGraph->setTimeWindowSeconds(historyLimit);
        diskGraph->setSingleSeries("Disk Usage", TelemetryGraph::AccentRole::Purple, diskHistory);
    }

    if (networkGraph)
    {
        networkGraph->setCapacity(historyLimit);
        networkGraph->setTimeWindowSeconds(historyLimit);
        networkGraph->setSeries({
            {"Download", TelemetryGraph::AccentRole::Green, downloadHistory},
            {"Upload", TelemetryGraph::AccentRole::Blue, uploadHistory}
        });
    }
}
