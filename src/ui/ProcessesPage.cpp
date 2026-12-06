#include "ProcessesPage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QFrame>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QTableWidgetItem>
#include <QString>
#include <QStringList>

namespace
{
class NumericTableItem : public QTableWidgetItem
{
public:
    NumericTableItem(const QString &text, double sortValue)
        : QTableWidgetItem(text)
    {
        setData(Qt::UserRole, sortValue);
    }

    bool operator<(const QTableWidgetItem &other) const override
    {
        return data(Qt::UserRole).toDouble() < other.data(Qt::UserRole).toDouble();
    }
};
}

ProcessesPage::ProcessesPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    // Process count and search
    QHBoxLayout *toolbarLayout = new QHBoxLayout();

    processCountLabel = new QLabel("0 processes", this);
    processCountLabel->setObjectName("sectionTitle");

    searchInput = new QLineEdit(this);
    searchInput->setPlaceholderText("Search by name or PID");
    searchInput->setClearButtonEnabled(true);
    searchInput->setFixedWidth(280);

    toolbarLayout->addWidget(processCountLabel);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(searchInput);

    mainLayout->addLayout(toolbarLayout);

    // Process table card
    QFrame *tableCard = new QFrame(this);
    tableCard->setObjectName("card");

    QVBoxLayout *tableLayout = new QVBoxLayout(tableCard);
    tableLayout->setContentsMargins(14, 14, 14, 14);

    // Process table
    processTable = new QTableWidget(tableCard);
    processTable->setColumnCount(5);
    processTable->setHorizontalHeaderLabels({
        "Process Name",
        "PID",
        "CPU %",
        "Memory",
        "Threads"
    });

    processTable->setObjectName("processTable");
    processTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setSelectionMode(QAbstractItemView::SingleSelection);
    processTable->setAlternatingRowColors(true);
    processTable->setShowGrid(false);
    processTable->verticalHeader()->setVisible(false);
    processTable->verticalHeader()->setDefaultSectionSize(36);

    processTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    processTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    processTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    processTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    processTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);

    processTable->setSortingEnabled(true);

    tableLayout->addWidget(processTable);
    mainLayout->addWidget(tableCard, 1);

    connect(searchInput, &QLineEdit::textChanged, this, [this]() {
        filterProcesses();
    });
}

void ProcessesPage::updateProcesses(const std::vector<ProcessInfo> &processes)
{
    currentProcesses = processes;
    filterProcesses();
}

void ProcessesPage::filterProcesses()
{
    QString searchText = searchInput->text().trimmed();

    processTable->setSortingEnabled(false);
    processTable->setRowCount(0);

    int visibleCount = 0;

    for (const ProcessInfo &process : currentProcesses)
    {
        QString processName = QString::fromStdString(process.name);
        QString processPid = QString::number(process.pid);

        bool matchesSearch =
            searchText.isEmpty()
            || processName.contains(searchText, Qt::CaseInsensitive)
            || processPid.contains(searchText, Qt::CaseInsensitive);

        if (!matchesSearch)
            continue;

        int row = processTable->rowCount();
        processTable->insertRow(row);

        double memoryMB = static_cast<double>(process.memoryBytes) / (1024.0 * 1024.0);
        QString memoryStr = (memoryMB >= 1024.0)
            ? QString::number(memoryMB / 1024.0, 'f', 2) + " GB"
            : QString::number(memoryMB, 'f', 1) + " MB";

        auto *nameItem = new QTableWidgetItem(processName);
        auto *pidItem = new NumericTableItem(processPid, static_cast<double>(process.pid));
        auto *cpuItem = new NumericTableItem(
            QString::number(process.cpuUsage, 'f', 1) + "%",
            process.cpuUsage
        );
        auto *memItem = new NumericTableItem(
            memoryStr,
            static_cast<double>(process.memoryBytes)
        );
        auto *threadsItem = new NumericTableItem(
            QString::number(process.threadCount),
            static_cast<double>(process.threadCount)
        );

        pidItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        cpuItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        memItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        threadsItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        processTable->setItem(row, 0, nameItem);
        processTable->setItem(row, 1, pidItem);
        processTable->setItem(row, 2, cpuItem);
        processTable->setItem(row, 3, memItem);
        processTable->setItem(row, 4, threadsItem);

        visibleCount++;
    }

    processTable->setSortingEnabled(true);
    processCountLabel->setText(QString("%1 processes").arg(visibleCount));
}
