#include "SchedulerPage.h"
#include "Theme.h"

#include "../scheduling/Process.h"
#include "../scheduling/ScheduleResult.h"
#include "../scheduling/algorithms/FCFS.h"
#include "../scheduling/algorithms/SJF.h"
#include "../scheduling/algorithms/Priority.h"
#include "../scheduling/algorithms/RoundRobin.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QFrame>
#include <QScrollArea>
#include <QAbstractItemView>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QToolTip>

#include <algorithm>
#include <vector>

class GanttChartWidget : public QWidget
{
public:
    explicit GanttChartWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setFixedHeight(88);
        setMouseTracking(true);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
                this, [this]() { update(); });
    }

    void setTimeline(const std::vector<GanttSegment> &timeline)
    {
        segments = timeline;
        hoveredIndex = -1;

        int minW = std::max(400, static_cast<int>(segments.size()) * 72);
        setMinimumWidth(segments.empty() ? 0 : minW);
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        const ThemeColors &c = ThemeManager::instance().colors();
        const bool dark = ThemeManager::instance().isDark();

        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        // Paint outer card background so rounded corners never reveal a dark seam
        p.fillRect(rect(), QColor(c.cardBg));

        QPainterPath trackClip;
        trackClip.addRoundedRect(rect(), 6.0, 6.0);
        p.fillPath(trackClip, QColor(c.tableAltBg));

        if (segments.empty())
        {
            p.setPen(QColor(c.textSecondary));
            p.drawText(rect(), Qt::AlignCenter, "Run the scheduler to generate an execution timeline");
            return;
        }

        const int padX = 18;
        const int barTop = 12;
        const int barH = 40;
        const int rulerY = barTop + barH + 8;
        const double availW = std::max(10.0, static_cast<double>(width() - padX * 2));

        int minStart = segments.front().startTime;
        int maxEnd = segments.back().endTime;
        for (const auto &s : segments)
        {
            minStart = std::min(minStart, s.startTime);
            maxEnd = std::max(maxEnd, s.endTime);
        }
        int totalDuration = std::max(1, maxEnd - minStart);

        const QList<QColor> palette = dark
            ? QList<QColor>{
                QColor("#1E3A5F"), QColor("#1B4332"), QColor("#4A3516"),
                QColor("#362659"), QColor("#4B202C"), QColor("#163D42")
            }
            : QList<QColor>{
                QColor("#DBEAFE"), QColor("#DCFCE7"), QColor("#FEF3C7"),
                QColor("#EDE9FE"), QColor("#FCE7F3"), QColor("#CFFAFE")
            };

        const QColor barTextColor(dark ? "#F1F5F9" : "#0F172A");
        const QColor rulerColor(c.textSecondary);
        const QColor tickColor(c.gridLine);

        barRects.clear();
        barRects.reserve(static_cast<int>(segments.size()));

        QFont nameFont = p.font();
        nameFont.setPointSize(11);
        nameFont.setWeight(QFont::DemiBold);

        QFont timeFont = p.font();
        timeFont.setPointSize(10);
        timeFont.setWeight(QFont::Normal);

        int lastLabelRight = -100;

        for (size_t i = 0; i < segments.size(); ++i)
        {
            const auto &seg = segments[i];
            double x1 = padX + availW * (seg.startTime - minStart) / static_cast<double>(totalDuration);
            double x2 = padX + availW * (seg.endTime - minStart) / static_cast<double>(totalDuration);
            double w = std::max(2.0, x2 - x1 - 2.0);
            if (i + 1 == segments.size())
                w = std::max(2.0, x2 - x1);

            QRectF barRect(x1, barTop, w, barH);
            barRects.append(barRect);

            QColor bg = (seg.pid == -1)
                ? QColor(c.ganttIdleBg)
                : palette[static_cast<int>(i % palette.size())];
            QColor fg = (seg.pid == -1)
                ? QColor(c.ganttIdleText)
                : barTextColor;

            QPainterPath barPath;
            barPath.addRoundedRect(barRect, 5.0, 5.0);
            p.fillPath(barPath, bg);

            if (static_cast<int>(i) == hoveredIndex)
            {
                p.setPen(QPen(QColor(c.accentBlue), 1.5));
                p.drawPath(barPath);
            }

            if (w >= 26.0)
            {
                p.setFont(nameFont);
                p.setPen(fg);
                QString label = p.fontMetrics().elidedText(
                    QString::fromStdString(seg.processName),
                    Qt::ElideRight,
                    static_cast<int>(w - 8)
                );
                p.drawText(barRect, Qt::AlignCenter, label);
            }

            // Start tick label
            p.setFont(timeFont);
            QString startText = QString::number(seg.startTime);
            int textW = std::max(24, p.fontMetrics().horizontalAdvance(startText) + 8);
            double labelLeft = x1 - textW * 0.5;
            if (labelLeft > lastLabelRight + 4)
            {
                p.setPen(tickColor);
                p.drawLine(QPointF(x1, barTop + barH + 2), QPointF(x1, barTop + barH + 6));
                p.setPen(rulerColor);
                p.drawText(QRectF(labelLeft, rulerY, textW, 18),
                           Qt::AlignHCenter | Qt::AlignVCenter,
                           startText);
                lastLabelRight = static_cast<int>(labelLeft + textW);
            }
        }

        // End tick label
        double endX = padX + availW;
        p.setFont(timeFont);
        QString endText = QString::number(maxEnd);
        int endW = std::max(24, p.fontMetrics().horizontalAdvance(endText) + 8);
        double endLeft = endX - endW * 0.5;
        if (endLeft > lastLabelRight + 4)
        {
            p.setPen(tickColor);
            p.drawLine(QPointF(endX, barTop + barH + 2), QPointF(endX, barTop + barH + 6));
            p.setPen(rulerColor);
            p.drawText(QRectF(endLeft, rulerY, endW, 18),
                       Qt::AlignHCenter | Qt::AlignVCenter,
                       endText);
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        int found = -1;
        for (int i = 0; i < barRects.size(); ++i)
        {
            if (barRects[i].contains(event->position()))
            {
                found = i;
                break;
            }
        }

        if (found != hoveredIndex)
        {
            hoveredIndex = found;
            update();
        }

        if (found >= 0 && found < static_cast<int>(segments.size()))
        {
            const auto &seg = segments[found];
            int dur = seg.endTime - seg.startTime;
            QToolTip::showText(
                event->globalPosition().toPoint(),
                QString("%1: %2 to %3 (%4 units)")
                    .arg(QString::fromStdString(seg.processName))
                    .arg(seg.startTime)
                    .arg(seg.endTime)
                    .arg(dur),
                this
            );
        }
        else
        {
            QToolTip::hideText();
        }

        QWidget::mouseMoveEvent(event);
    }

    void leaveEvent(QEvent *event) override
    {
        if (hoveredIndex != -1)
        {
            hoveredIndex = -1;
            update();
        }
        QWidget::leaveEvent(event);
    }

private:
    std::vector<GanttSegment> segments;
    QVector<QRectF> barRects;
    int hoveredIndex = -1;
};

static QFrame *createCard(QWidget *parent = nullptr)
{
    QFrame *card = new QFrame(parent);
    card->setObjectName("schedulerCard");
    return card;
}

static QLabel *createSectionTitle(const QString &text)
{
    QLabel *label = new QLabel(text);
    label->setObjectName("sectionTitle");
    return label;
}

SchedulerPage::SchedulerPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    QScrollArea *pageScroll = new QScrollArea(this);
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    pageScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget *content = new QWidget;
    content->setObjectName("scrollContent");

    QVBoxLayout *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(24, 20, 14, 24);
    mainLayout->setSpacing(16);

    // Algorithm configuration card
    QFrame *algorithmCard = createCard();
    QVBoxLayout *algorithmLayout = new QVBoxLayout(algorithmCard);
    algorithmLayout->setContentsMargins(18, 16, 18, 16);
    algorithmLayout->setSpacing(12);

    algorithmLayout->addWidget(createSectionTitle("Algorithm Configuration"));

    QHBoxLayout *controlsLayout = new QHBoxLayout;
    controlsLayout->setSpacing(14);

    QVBoxLayout *algorithmColumn = new QVBoxLayout;
    algorithmColumn->setSpacing(6);

    QLabel *algorithmLabel = new QLabel("Scheduling Algorithm");
    algorithmLabel->setObjectName("mutedText");

    algorithmSelector = new QComboBox;
    algorithmSelector->addItems({
        "FCFS",
        "SJF (Non-preemptive)",
        "Priority (Non-preemptive)",
        "Round Robin"
    });
    algorithmSelector->setMinimumWidth(220);

    algorithmColumn->addWidget(algorithmLabel);
    algorithmColumn->addWidget(algorithmSelector);

    QVBoxLayout *quantumColumn = new QVBoxLayout;
    quantumColumn->setSpacing(6);

    QLabel *quantumLabel = new QLabel("Time Quantum");
    quantumLabel->setObjectName("mutedText");

    timeQuantum = new QSpinBox;
    timeQuantum->setRange(1, 100);
    timeQuantum->setValue(2);

    quantumColumn->addWidget(quantumLabel);
    quantumColumn->addWidget(timeQuantum);

    controlsLayout->addLayout(algorithmColumn);
    controlsLayout->addLayout(quantumColumn);
    controlsLayout->addStretch();

    algorithmLayout->addLayout(controlsLayout);
    mainLayout->addWidget(algorithmCard);

    timeQuantum->setVisible(false);
    quantumLabel->setVisible(false);

    connect(algorithmSelector, &QComboBox::currentIndexChanged,
            this, [this, quantumLabel](int index)
    {
        bool isRoundRobin = (index == 3);
        timeQuantum->setVisible(isRoundRobin);
        quantumLabel->setVisible(isRoundRobin);
    });

    // Process configuration card
    QFrame *processCard = createCard();
    QVBoxLayout *processLayout = new QVBoxLayout(processCard);
    processLayout->setContentsMargins(18, 16, 18, 16);
    processLayout->setSpacing(12);

    QHBoxLayout *processHeading = new QHBoxLayout;
    processHeading->addWidget(createSectionTitle("Process Configuration"));
    processHeading->addStretch();

    QLabel *processHint = new QLabel("Double-click or click a selected cell to edit");
    processHint->setObjectName("mutedText");
    processHeading->addWidget(processHint);
    processLayout->addLayout(processHeading);

    processTable = new QTableWidget(0, 5);
    processTable->setHorizontalHeaderLabels({
        "PID",
        "Process Name",
        "Arrival Time",
        "Burst Time",
        "Priority"
    });
    processTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    processTable->verticalHeader()->setVisible(false);
    processTable->verticalHeader()->setDefaultSectionSize(38);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    processTable->setEditTriggers(
        QAbstractItemView::DoubleClicked
        | QAbstractItemView::SelectedClicked
        | QAbstractItemView::EditKeyPressed
        | QAbstractItemView::AnyKeyPressed
    );
    processTable->setAlternatingRowColors(true);
    processTable->setShowGrid(false);
    processTable->setMinimumHeight(200);

    processLayout->addWidget(processTable);

    QHBoxLayout *processButtons = new QHBoxLayout;
    processButtons->setSpacing(10);

    QPushButton *addButton = new QPushButton("+ Add Process");
    QPushButton *deleteButton = new QPushButton("Delete Selected");
    deleteButton->setObjectName("dangerButton");

    QPushButton *runButton = new QPushButton("Run Scheduler");
    runButton->setObjectName("primaryButton");

    addButton->setCursor(Qt::PointingHandCursor);
    deleteButton->setCursor(Qt::PointingHandCursor);
    runButton->setCursor(Qt::PointingHandCursor);

    processButtons->addWidget(addButton);
    processButtons->addWidget(deleteButton);
    processButtons->addStretch();
    processButtons->addWidget(runButton);

    processLayout->addLayout(processButtons);
    mainLayout->addWidget(processCard);

    // Gantt chart card
    QFrame *ganttCard = createCard();
    QVBoxLayout *ganttMainLayout = new QVBoxLayout(ganttCard);
    ganttMainLayout->setContentsMargins(18, 16, 18, 16);
    ganttMainLayout->setSpacing(12);

    QHBoxLayout *ganttHeading = new QHBoxLayout;
    ganttHeading->addWidget(createSectionTitle("Execution Timeline"));
    ganttHeading->addStretch();

    statusLabel = new QLabel("");
    statusLabel->setObjectName("mutedText");
    ganttHeading->addWidget(statusLabel);

    ganttMainLayout->addLayout(ganttHeading);

    QScrollArea *ganttScroll = new QScrollArea;
    ganttScroll->setWidgetResizable(true);
    ganttScroll->setFrameShape(QFrame::NoFrame);
    ganttScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ganttScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ganttScroll->setFixedHeight(102);
    ganttScroll->viewport()->setAutoFillBackground(false);
    ganttScroll->viewport()->setStyleSheet("background: transparent;");
    ganttScroll->setStyleSheet("QScrollArea { background: transparent; }");

    ganttChart = new GanttChartWidget;
    ganttScroll->setWidget(ganttChart);

    ganttMainLayout->addWidget(ganttScroll);
    mainLayout->addWidget(ganttCard);

    // Performance metrics
    QGridLayout *metricsGrid = new QGridLayout;
    metricsGrid->setSpacing(12);

    auto createMetric = [](const QString &heading, QLabel **value)
    {
        QFrame *card = createCard();

        QVBoxLayout *layout = new QVBoxLayout(card);
        layout->setContentsMargins(16, 14, 16, 14);
        layout->setSpacing(6);

        QLabel *label = new QLabel(heading);
        label->setObjectName("cardTitle");

        *value = new QLabel("--");
        (*value)->setObjectName("metricValueSmall");

        layout->addWidget(label);
        layout->addWidget(*value);

        return card;
    };

    metricsGrid->addWidget(createMetric("Avg Waiting Time", &waitingValue), 0, 0);
    metricsGrid->addWidget(createMetric("Avg Turnaround Time", &turnaroundValue), 0, 1);
    metricsGrid->addWidget(createMetric("Avg Response Time", &responseValue), 0, 2);
    metricsGrid->addWidget(createMetric("CPU Utilization", &utilizationValue), 0, 3);

    mainLayout->addLayout(metricsGrid);

    // Individual process results
    QFrame *resultsCard = createCard();
    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsCard);
    resultsLayout->setContentsMargins(18, 16, 18, 16);
    resultsLayout->setSpacing(12);

    resultsLayout->addWidget(createSectionTitle("Process Results"));

    metricsTable = new QTableWidget(0, 5);
    metricsTable->setHorizontalHeaderLabels({
        "Process",
        "Completion Time",
        "Turnaround Time",
        "Waiting Time",
        "Response Time"
    });
    metricsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    metricsTable->verticalHeader()->setVisible(false);
    metricsTable->verticalHeader()->setDefaultSectionSize(36);
    metricsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    metricsTable->setSelectionMode(QAbstractItemView::NoSelection);
    metricsTable->setAlternatingRowColors(true);
    metricsTable->setShowGrid(false);
    metricsTable->setMinimumHeight(156);

    resultsLayout->addWidget(metricsTable);
    mainLayout->addWidget(resultsCard);
    mainLayout->addStretch();

    pageScroll->setWidget(content);
    outerLayout->addWidget(pageScroll);

    // Initial sample data
    addProcess();
    addProcess();
    addProcess();

    processTable->item(0, 1)->setText("P1");
    processTable->item(0, 2)->setText("0");
    processTable->item(0, 3)->setText("5");
    processTable->item(0, 4)->setText("2");

    processTable->item(1, 1)->setText("P2");
    processTable->item(1, 2)->setText("1");
    processTable->item(1, 3)->setText("4");
    processTable->item(1, 4)->setText("1");

    processTable->item(2, 1)->setText("P3");
    processTable->item(2, 2)->setText("2");
    processTable->item(2, 3)->setText("3");
    processTable->item(2, 4)->setText("3");

    connect(addButton, &QPushButton::clicked, this, &SchedulerPage::addProcess);
    connect(deleteButton, &QPushButton::clicked, this, &SchedulerPage::deleteProcess);
    connect(runButton, &QPushButton::clicked, this, &SchedulerPage::runScheduler);

    runScheduler();
}

void SchedulerPage::addProcess()
{
    int row = processTable->rowCount();
    int nextPID = 1;

    for (int i = 0; i < row; ++i)
    {
        if (processTable->item(i, 0))
            nextPID = std::max(nextPID, processTable->item(i, 0)->text().toInt() + 1);
    }

    processTable->insertRow(row);
    for (int col = 0; col < 5; ++col)
    {
        QString text;
        switch (col)
        {
            case 0: text = QString::number(nextPID); break;
            case 1: text = "P" + QString::number(nextPID); break;
            case 2: text = "0"; break;
            case 3: text = "5"; break;
            case 4: text = "1"; break;
        }
        auto *item = new QTableWidgetItem(text);
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        processTable->setItem(row, col, item);
    }

    processTable->setCurrentCell(row, 2);
    processTable->scrollToBottom();
    processTable->setFocus();
}

void SchedulerPage::deleteProcess()
{
    int row = processTable->currentRow();

    if (row >= 0)
    {
        processTable->removeRow(row);
    }
    else
    {
        QMessageBox::information(
            this,
            "Select Process",
            "Select a process row before deleting."
        );
    }
}

void SchedulerPage::runScheduler()
{
    std::vector<Process> processes;

    for (int row = 0; row < processTable->rowCount(); row++)
    {
        bool pidOk, arrivalOk, burstOk, priorityOk;

        int pid = processTable->item(row, 0)->text().toInt(&pidOk);
        QString name = processTable->item(row, 1)->text();
        int arrival = processTable->item(row, 2)->text().toInt(&arrivalOk);
        int burst = processTable->item(row, 3)->text().toInt(&burstOk);
        int priority = processTable->item(row, 4)->text().toInt(&priorityOk);

        if (!pidOk || !arrivalOk || !burstOk || !priorityOk ||
            name.trimmed().isEmpty() ||
            arrival < 0 || burst <= 0 || priority <= 0)
        {
            QMessageBox::warning(
                this,
                "Invalid Process",
                "Check process values: arrival >= 0, burst > 0, priority > 0."
            );
            return;
        }

        for (const auto &existing : processes)
        {
            if (existing.pid == pid)
            {
                QMessageBox::warning(
                    this,
                    "Duplicate PID",
                    "Every process must have a unique PID."
                );
                return;
            }
        }

        processes.push_back({
            pid,
            name.toStdString(),
            arrival,
            burst,
            priority
        });
    }

    if (processes.empty())
    {
        QMessageBox::warning(
            this,
            "No Processes",
            "Add at least one process before running the scheduler."
        );
        return;
    }

    ScheduleResult result;
    int selected = algorithmSelector->currentIndex();

    if (selected == 0)
    {
        FCFS scheduler;
        result = scheduler.schedule(processes);
    }
    else if (selected == 1)
    {
        SJF scheduler;
        result = scheduler.schedule(processes);
    }
    else if (selected == 2)
    {
        Priority scheduler;
        result = scheduler.schedule(processes);
    }
    else
    {
        RoundRobin scheduler(timeQuantum->value());
        result = scheduler.schedule(processes);
    }

    ganttChart->setTimeline(result.timeline);

    statusLabel->setText(
        QString("%1 segments").arg(result.timeline.size())
    );

    waitingValue->setText(QString::number(result.averageWaitingTime, 'f', 2));
    turnaroundValue->setText(QString::number(result.averageTurnaroundTime, 'f', 2));
    responseValue->setText(QString::number(result.averageResponseTime, 'f', 2));
    utilizationValue->setText(QString("%1%").arg(result.cpuUtilization, 0, 'f', 1));

    metricsTable->setRowCount(0);

    for (const auto &metric : result.processMetrics)
    {
        int row = metricsTable->rowCount();
        metricsTable->insertRow(row);

        metricsTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(metric.name)));
        metricsTable->setItem(row, 1, new QTableWidgetItem(QString::number(metric.completionTime)));
        metricsTable->setItem(row, 2, new QTableWidgetItem(QString::number(metric.turnaroundTime)));
        metricsTable->setItem(row, 3, new QTableWidgetItem(QString::number(metric.waitingTime)));
        metricsTable->setItem(row, 4, new QTableWidgetItem(QString::number(metric.responseTime)));
    }
}
