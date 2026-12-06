
#include "PageReplacementWidget.h"

#include "../../memory/MemorySimulator.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QLabel>
#include <QPushButton>
#include <QHeaderView>
#include <QFrame>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QAbstractItemView>
#include <QRegularExpression>
#include <QColor>
#include <QStringList>

#include <vector>
#include <exception>

// Card styling
static QFrame *createMemoryCard()
{
    QFrame *card = new QFrame();

    card->setStyleSheet(R"(
        QFrame {
            background: #FFFFFF;
            border: 1px solid #E6E8EC;
            border-radius: 12px;
        }
    )");

    return card;
}

// Section heading
static QLabel *createMemoryTitle(const QString &text)
{
    QLabel *label = new QLabel(text);

    label->setStyleSheet(R"(
        font-size: 15px;
        font-weight: 700;
        color: #1A1D1F;
    )");

    return label;
}

// Constructor
PageReplacementWidget::PageReplacementWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(24, 22, 24, 22);
    mainLayout->setSpacing(18);

    // ==========================================
    // 1. SIMULATION SETUP
    // ==========================================

    QFrame *setupCard = createMemoryCard();

    QVBoxLayout *setupLayout = new QVBoxLayout(setupCard);

    setupLayout->setContentsMargins(20, 18, 20, 18);
    setupLayout->setSpacing(14);

    setupLayout->addWidget(
        createMemoryTitle("Simulation Setup")
    );

    QGridLayout *setupGrid = new QGridLayout;

    setupGrid->setHorizontalSpacing(16);
    setupGrid->setVerticalSpacing(8);

    // Reference string

    QLabel *referenceLabel = new QLabel("Reference String");

    referenceInput = new QLineEdit(
        "7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2"
    );

    referenceInput->setPlaceholderText(
        "Enter page numbers separated by commas"
    );

    referenceInput->setMinimumHeight(38);

    // Frame count

    QLabel *frameLabel = new QLabel("Number of Frames");

    frameSelector = new QSpinBox();

    frameSelector->setRange(1, 10);
    frameSelector->setValue(3);
    frameSelector->setMinimumHeight(38);

    // Algorithm

    QLabel *algorithmLabel = new QLabel("Algorithm");

    algorithmSelector = new QComboBox();

    algorithmSelector->addItems({
        "FIFO",
        "LRU",
        "Optimal"
    });

    algorithmSelector->setMinimumHeight(38);

    // Presets

    QLabel *presetLabel = new QLabel("Presets");

    QComboBox *presetSelector = new QComboBox();

    presetSelector->addItems({
        "Custom",
        "Textbook Example",
        "Belady's Anomaly String"
    });

    presetSelector->setMinimumHeight(38);

    // Grid arrangement

    setupGrid->addWidget(referenceLabel, 0, 0, 1, 3);
    setupGrid->addWidget(referenceInput, 1, 0, 1, 3);

    setupGrid->addWidget(frameLabel, 2, 0);
    setupGrid->addWidget(algorithmLabel, 2, 1);
    setupGrid->addWidget(presetLabel, 2, 2);

    setupGrid->addWidget(frameSelector, 3, 0);
    setupGrid->addWidget(algorithmSelector, 3, 1);
    setupGrid->addWidget(presetSelector, 3, 2);

    setupLayout->addLayout(setupGrid);

    // Buttons

    QHBoxLayout *setupActions = new QHBoxLayout;

    QPushButton *randomButton = new QPushButton("Randomize");

    runButton = new QPushButton("Run Simulation");

    randomButton->setMinimumHeight(38);
    runButton->setMinimumHeight(38);

    randomButton->setStyleSheet(R"(
        QPushButton {
            background: #F0F2F5;
            border: 1px solid #E6E8EC;
            border-radius: 7px;
            padding: 8px 16px;
            font-weight: 600;
            color: #353B43;
        }

        QPushButton:hover {
            background: #E6E9ED;
        }
    )");

    runButton->setStyleSheet(R"(
        QPushButton {
            background: #167C52;
            color: white;
            border: none;
            border-radius: 7px;
            padding: 8px 20px;
            font-weight: 700;
        }

        QPushButton:hover {
            background: #116641;
        }
    )");

    setupActions->addWidget(randomButton);
    setupActions->addStretch();
    setupActions->addWidget(runButton);

    setupLayout->addLayout(setupActions);

    mainLayout->addWidget(setupCard);

    // ==========================================
    // 2. MEMORY FRAME VISUALIZATION
    // ==========================================

    QFrame *visualCard = createMemoryCard();

    QVBoxLayout *visualLayout = new QVBoxLayout(visualCard);

    visualLayout->setContentsMargins(20, 18, 20, 18);
    visualLayout->setSpacing(14);

    QHBoxLayout *visualHeading = new QHBoxLayout;

    visualHeading->addWidget(
        createMemoryTitle("Memory Frame Visualization")
    );

    visualHeading->addStretch();

    statusLabel = new QLabel("Waiting for simulation");

    statusLabel->setStyleSheet(
        "font-size: 11px; color: #9298A2;"
    );

    visualHeading->addWidget(statusLabel);

    visualLayout->addLayout(visualHeading);

    frameTable = new QTableWidget(0, 0);

    frameTable->setMinimumHeight(180);

    frameTable->verticalHeader()->setVisible(true);

    frameTable->horizontalHeader()->setDefaultSectionSize(65);

    frameTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
    );

    frameTable->verticalHeader()->setDefaultSectionSize(42);

    frameTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    frameTable->setSelectionMode(
        QAbstractItemView::NoSelection
    );

    frameTable->setShowGrid(false);

    frameTable->setStyleSheet(R"(
        QTableWidget {
            background: #FFFFFF;
            border: 1px solid #E6E8EC;
            border-radius: 8px;
            color: #353B43;
            font-size: 12px;
        }

        QHeaderView::section {
            background: #F0F2F5;
            color: #626A75;
            border: none;
            padding: 9px;
            font-size: 11px;
            font-weight: 700;
        }
    )");

    visualLayout->addWidget(frameTable);

    mainLayout->addWidget(visualCard);

    // ==========================================
    // 3. SIMULATION RESULTS
    // ==========================================

    QFrame *resultsCard = createMemoryCard();

    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsCard);

    resultsLayout->setContentsMargins(20, 18, 20, 18);
    resultsLayout->setSpacing(14);

    resultsLayout->addWidget(
        createMemoryTitle("Simulation Results")
    );

    QGridLayout *metricsGrid = new QGridLayout;

    // Metric card creator

    auto createMetric = [](const QString &title, QLabel **value)
    {
        QFrame *card = createMemoryCard();

        QVBoxLayout *layout = new QVBoxLayout(card);

        layout->setContentsMargins(14, 12, 14, 12);
        layout->setSpacing(6);

        QLabel *heading = new QLabel(title);

        heading->setStyleSheet(
            "font-size: 11px; color: #7C828D;"
        );

        *value = new QLabel("--");

        (*value)->setStyleSheet(R"(
            font-size: 23px;
            font-weight: 750;
            color: #1A1D1F;
        )");

        layout->addWidget(heading);
        layout->addWidget(*value);

        return card;
    };

    metricsGrid->addWidget(
        createMetric("Page Faults", &faultValue), 0, 0
    );

    metricsGrid->addWidget(
        createMetric("Page Hits", &hitValue), 0, 1
    );

    metricsGrid->addWidget(
        createMetric("Hit Ratio", &hitRatioValue), 0, 2
    );

    metricsGrid->addWidget(
        createMetric("Fault Ratio", &faultRatioValue), 0, 3
    );

    resultsLayout->addLayout(metricsGrid);

    // Event table

    resultsTable = new QTableWidget(0, 4);

    resultsTable->setHorizontalHeaderLabels({
        "Time",
        "Requested Page",
        "Result",
        "Evicted Page"
    });

    resultsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    resultsTable->verticalHeader()->setVisible(false);

    resultsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    resultsTable->setSelectionMode(
        QAbstractItemView::NoSelection
    );

    resultsTable->setShowGrid(false);
    resultsTable->setMinimumHeight(160);

    resultsTable->setStyleSheet(R"(
        QTableWidget {
            background: #FFFFFF;
            alternate-background-color: #FAFBFC;
            border: 1px solid #E6E8EC;
            border-radius: 8px;
            color: #353B43;
            font-size: 12px;
        }

        QTableWidget::item {
            padding: 8px;
            border: none;
        }

        QHeaderView::section {
            background: #F0F2F5;
            color: #626A75;
            border: none;
            padding: 10px;
            font-size: 10px;
            font-weight: 700;
        }
    )");

    resultsLayout->addWidget(resultsTable);

    mainLayout->addWidget(resultsCard);

    mainLayout->addStretch();

    // ==========================================
    // 4. SIGNAL CONNECTIONS
    // ==========================================

    // Preset selection

    connect(
        presetSelector,
        &QComboBox::currentIndexChanged,
        this,
        [this, presetSelector](int index)
        {
            if (index == 1)
            {
                referenceInput->setText(
                    "7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2"
                );

                frameSelector->setValue(3);
            }
            else if (index == 2)
            {
                referenceInput->setText(
                    "1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5"
                );

                frameSelector->setValue(3);
            }
        }
    );

    // Randomize

    connect(
        randomButton,
        &QPushButton::clicked,
        this,
        &PageReplacementWidget::randomizeReferenceString
    );

    // Run simulation

    connect(
        runButton,
        &QPushButton::clicked,
        this,
        &PageReplacementWidget::runSimulation
    );
}

// ==========================================
// RANDOMIZE REFERENCE STRING
// ==========================================

void PageReplacementWidget::randomizeReferenceString()
{
    QStringList values;

    for (int i = 0; i < 13; i++)
    {
        int page = QRandomGenerator::global()->bounded(0, 8);

        values.append(QString::number(page));
    }

    referenceInput->setText(values.join(", "));
}

// ==========================================
// RUN SIMULATION
// ==========================================

void PageReplacementWidget::runSimulation()
{
    // Parse reference string

    QStringList tokens = referenceInput->text().split(
        QRegularExpression("[,\\s]+"),
        Qt::SkipEmptyParts
    );

    if (tokens.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Invalid Reference String",
            "Enter at least one page number."
        );

        return;
    }

    std::vector<int> referenceString;

    for (const QString &token : tokens)
    {
        bool ok = false;

        int page = token.toInt(&ok);

        if (!ok || page < 0)
        {
            QMessageBox::warning(
                this,
                "Invalid Reference String",
                "Only non-negative integer page numbers are allowed."
            );

            return;
        }

        referenceString.push_back(page);
    }

    // Select algorithm

    ReplacementAlgorithm algorithm;

    int selected = algorithmSelector->currentIndex();

    if (selected == 0)
        algorithm = ReplacementAlgorithm::FIFO;
    else if (selected == 1)
        algorithm = ReplacementAlgorithm::LRU;
    else
        algorithm = ReplacementAlgorithm::OPTIMAL;

    // Run simulator

    MemorySimulator simulator;

    MemorySimulationResult result;

    try
    {
        result = simulator.run(
            referenceString,
            frameSelector->value(),
            algorithm
        );
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Simulation Error",
            error.what()
        );

        return;
    }

    // ======================================
    // UPDATE FRAME VISUALIZATION
    // ======================================

    frameTable->clear();

    frameTable->setRowCount(frameSelector->value());

    frameTable->setColumnCount(
        static_cast<int>(result.steps.size())
    );

    QStringList headers;

    for (size_t i = 0; i < result.steps.size(); i++)
    {
        headers.append(
            QString::number(result.steps[i].timeStep)
        );
    }

    frameTable->setHorizontalHeaderLabels(headers);

    for (size_t column = 0; column < result.steps.size(); column++)
    {
        const auto &step = result.steps[column];

        for (int row = 0; row < frameSelector->value(); row++)
        {
            int page = step.frames[row];

            QString displayValue = page == -1
                ? "-"
                : QString::number(page);

            QTableWidgetItem *item = new QTableWidgetItem(
                displayValue
            );

            item->setTextAlignment(Qt::AlignCenter);

            if (step.hit)
            {
                item->setBackground(QColor("#DDF1E5"));
            }
            else if (step.pageFault)
            {
                item->setBackground(QColor("#FCE3E3"));
            }

            if (step.replacedFrameIndex == row)
            {
                item->setBackground(QColor("#F7D9A8"));
            }

            frameTable->setItem(row, column, item);
        }
    }

    // ======================================
    // UPDATE METRICS
    // ======================================

    faultValue->setText(
        QString::number(result.totalFaults)
    );

    hitValue->setText(
        QString::number(result.totalHits)
    );

    hitRatioValue->setText(
        QString("%1%").arg(
            result.hitRatio * 100.0, 0, 'f', 2
        )
    );

    faultRatioValue->setText(
        QString("%1%").arg(
            result.faultRatio * 100.0, 0, 'f', 2
        )
    );

    // ======================================
    // UPDATE EVENT TABLE
    // ======================================

    resultsTable->setRowCount(0);

    for (const auto &step : result.steps)
    {
        int row = resultsTable->rowCount();

        resultsTable->insertRow(row);

        resultsTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::number(step.timeStep)
            )
        );

        resultsTable->setItem(
            row, 1,
            new QTableWidgetItem(
                QString::number(step.requestedPage)
            )
        );

        resultsTable->setItem(
            row, 2,
            new QTableWidgetItem(
                step.hit ? "HIT" : "FAULT"
            )
        );

        resultsTable->setItem(
            row, 3,
            new QTableWidgetItem(
                step.evictedPage == -1
                    ? "-"
                    : QString::number(step.evictedPage)
            )
        );
    }

    // Completion status

    statusLabel->setText(
        QString("Completed | %1 references").arg(
            static_cast<qulonglong>(result.steps.size())
        )
    );
}
