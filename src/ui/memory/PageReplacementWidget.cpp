#include "PageReplacementWidget.h"
#include "../Theme.h"

#include "../../memory/MemorySimulator.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QFrame>
#include <QColor>
#include <QAbstractItemView>
#include <QRegularExpression>
#include <QTableWidgetItem>
#include <QScrollArea>

#include <vector>
#include <QStringList>

PageReplacementWidget::PageReplacementWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget;
    content->setObjectName("scrollContent");

    auto *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(24, 20, 14, 24);
    mainLayout->setSpacing(16);

    // Setup card
    auto *setupCard = new QFrame;
    setupCard->setObjectName("card");
    auto *setupLayout = new QVBoxLayout(setupCard);
    setupLayout->setContentsMargins(18, 16, 18, 16);
    setupLayout->setSpacing(12);

    auto *setupTitle = new QLabel("Simulation Setup");
    setupTitle->setObjectName("sectionTitle");
    setupLayout->addWidget(setupTitle);

    auto *controls = new QGridLayout;
    controls->setHorizontalSpacing(12);
    controls->setVerticalSpacing(8);

    auto *refLabel = new QLabel("Reference string");
    refLabel->setObjectName("mutedText");
    controls->addWidget(refLabel, 0, 0);

    referenceInput = new QLineEdit("7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2");
    controls->addWidget(referenceInput, 1, 0, 1, 2);

    auto *framesLabel = new QLabel("Frames");
    framesLabel->setObjectName("mutedText");
    controls->addWidget(framesLabel, 0, 2);

    frameSelector = new QSpinBox;
    frameSelector->setRange(1, 10);
    frameSelector->setValue(3);
    controls->addWidget(frameSelector, 1, 2);

    auto *algoLabel = new QLabel("Algorithm");
    algoLabel->setObjectName("mutedText");
    controls->addWidget(algoLabel, 0, 3);

    algorithmSelector = new QComboBox;
    algorithmSelector->addItem("FIFO");
    algorithmSelector->addItem("LRU");
    algorithmSelector->addItem("Optimal");
    controls->addWidget(algorithmSelector, 1, 3);

    setupLayout->addLayout(controls);

    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->setSpacing(10);

    auto *randomButton = new QPushButton("Randomize");
    auto *presetButton = new QPushButton("Use Sample");
    runButton = new QPushButton("Run Simulation");
    runButton->setObjectName("primaryButton");

    randomButton->setCursor(Qt::PointingHandCursor);
    presetButton->setCursor(Qt::PointingHandCursor);
    runButton->setCursor(Qt::PointingHandCursor);

    buttonLayout->addWidget(randomButton);
    buttonLayout->addWidget(presetButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(runButton);

    setupLayout->addLayout(buttonLayout);
    mainLayout->addWidget(setupCard);

    // Metrics
    auto *metricsLayout = new QGridLayout;
    metricsLayout->setSpacing(12);

    auto createMetric = [](const QString &title, QLabel **valueLabel) {
        auto *card = new QFrame;
        card->setObjectName("card");

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(16, 14, 16, 14);
        layout->setSpacing(6);

        auto *titleLabel = new QLabel(title);
        titleLabel->setObjectName("cardTitle");

        *valueLabel = new QLabel("0");
        (*valueLabel)->setObjectName("metricValueSmall");

        layout->addWidget(titleLabel);
        layout->addWidget(*valueLabel);

        return card;
    };

    metricsLayout->addWidget(createMetric("Page Faults", &faultValue), 0, 0);
    metricsLayout->addWidget(createMetric("Page Hits", &hitValue), 0, 1);
    metricsLayout->addWidget(createMetric("Hit Ratio", &hitRatioValue), 0, 2);
    metricsLayout->addWidget(createMetric("Fault Ratio", &faultRatioValue), 0, 3);

    mainLayout->addLayout(metricsLayout);

    // Frame visualization
    auto *visualCard = new QFrame;
    visualCard->setObjectName("card");

    auto *visualLayout = new QVBoxLayout(visualCard);
    visualLayout->setContentsMargins(18, 16, 18, 16);
    visualLayout->setSpacing(10);

    auto *visualHeader = new QHBoxLayout;
    auto *visualTitle = new QLabel("Frame Timeline");
    visualTitle->setObjectName("sectionTitle");

    statusLabel = new QLabel("");
    statusLabel->setObjectName("mutedText");

    visualHeader->addWidget(visualTitle);
    visualHeader->addStretch();
    visualHeader->addWidget(statusLabel);
    visualLayout->addLayout(visualHeader);

    frameTable = new QTableWidget;
    frameTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    frameTable->setSelectionMode(QAbstractItemView::NoSelection);
    frameTable->setShowGrid(false);
    frameTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    frameTable->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    frameTable->verticalHeader()->setDefaultSectionSize(36);
    frameTable->setMinimumHeight(148);

    visualLayout->addWidget(frameTable);
    mainLayout->addWidget(visualCard);

    // Results
    auto *resultsCard = new QFrame;
    resultsCard->setObjectName("card");

    auto *resultsLayout = new QVBoxLayout(resultsCard);
    resultsLayout->setContentsMargins(18, 16, 18, 16);
    resultsLayout->setSpacing(10);

    auto *resultsTitle = new QLabel("Step Log");
    resultsTitle->setObjectName("sectionTitle");
    resultsLayout->addWidget(resultsTitle);

    resultsTable = new QTableWidget;
    resultsTable->setColumnCount(5);
    resultsTable->setHorizontalHeaderLabels({
        "Step", "Requested Page", "Result", "Evicted Page", "Explanation"
    });
    resultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    resultsTable->verticalHeader()->setVisible(false);
    resultsTable->verticalHeader()->setDefaultSectionSize(36);
    resultsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    resultsTable->setSelectionMode(QAbstractItemView::NoSelection);
    resultsTable->setAlternatingRowColors(true);
    resultsTable->setShowGrid(false);
    resultsTable->setMinimumHeight(240);

    resultsLayout->addWidget(resultsTable);
    mainLayout->addWidget(resultsCard);
    mainLayout->addStretch();

    scrollArea->setWidget(content);
    outerLayout->addWidget(scrollArea);

    connect(runButton, &QPushButton::clicked,
            this, &PageReplacementWidget::runSimulation);

    connect(randomButton, &QPushButton::clicked,
            this, &PageReplacementWidget::randomizeReferenceString);

    connect(presetButton, &QPushButton::clicked, this, [this]() {
        referenceInput->setText("1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5");
        frameSelector->setValue(3);
        algorithmSelector->setCurrentIndex(0);
    });

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, [this]() {
        if (hasResult)
            renderResults();
    });

    runSimulation();
}

void PageReplacementWidget::randomizeReferenceString()
{
    QStringList values;
    for (int i = 0; i < 13; ++i)
        values.append(QString::number(QRandomGenerator::global()->bounded(8)));
    referenceInput->setText(values.join(", "));
}

void PageReplacementWidget::runSimulation()
{
    QString input = referenceInput->text().trimmed();

    if (input.isEmpty())
    {
        QMessageBox::warning(this, "Invalid Input", "Please enter a reference string.");
        return;
    }

    QStringList tokens = input.split(QRegularExpression("[,\\s]+"), Qt::SkipEmptyParts);
    std::vector<int> referenceString;

    for (const QString &token : tokens)
    {
        bool valid = false;
        int value = token.toInt(&valid);

        if (!valid || value < 0)
        {
            QMessageBox::warning(
                this,
                "Invalid Reference String",
                "Enter only non-negative integers separated by commas or spaces."
            );
            return;
        }

        referenceString.push_back(value);
    }

    ReplacementAlgorithm algorithm = ReplacementAlgorithm::FIFO;
    if (algorithmSelector->currentText() == "LRU")
        algorithm = ReplacementAlgorithm::LRU;
    else if (algorithmSelector->currentText() == "Optimal")
        algorithm = ReplacementAlgorithm::OPTIMAL;

    try
    {
        MemorySimulator simulator;
        lastResult = simulator.run(referenceString, frameSelector->value(), algorithm);
        lastFrameCount = frameSelector->value();
        hasResult = true;
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Simulation Error", QString::fromStdString(error.what()));
        return;
    }

    faultValue->setText(QString::number(lastResult.totalFaults));
    hitValue->setText(QString::number(lastResult.totalHits));
    hitRatioValue->setText(QString::number(lastResult.hitRatio * 100.0, 'f', 1) + "%");
    faultRatioValue->setText(QString::number(lastResult.faultRatio * 100.0, 'f', 1) + "%");

    statusLabel->setText(
        QString("%1 references · %2 · %3 frames")
            .arg(referenceString.size())
            .arg(algorithmSelector->currentText())
            .arg(lastFrameCount)
    );

    renderResults();
}

void PageReplacementWidget::renderResults()
{
    const ThemeColors &c = ThemeManager::instance().colors();
    const int frameCount = lastFrameCount;
    const int stepCount = static_cast<int>(lastResult.steps.size());

    frameTable->clear();
    frameTable->setRowCount(frameCount);
    frameTable->setColumnCount(stepCount);

    QStringList headers;
    for (int i = 0; i < stepCount; ++i)
        headers << QString::number(i + 1);
    frameTable->setHorizontalHeaderLabels(headers);

    for (int row = 0; row < frameCount; ++row)
    {
        frameTable->setVerticalHeaderItem(
            row,
            new QTableWidgetItem(QString("Frame %1").arg(row + 1))
        );
    }

    resultsTable->setRowCount(stepCount);

    for (int column = 0; column < stepCount; ++column)
    {
        const auto &step = lastResult.steps[column];

        for (int row = 0; row < frameCount; ++row)
        {
            QString value = "-";
            if (row < static_cast<int>(step.frames.size()) && step.frames[row] != -1)
                value = QString::number(step.frames[row]);

            auto *cell = new QTableWidgetItem(value);
            cell->setTextAlignment(Qt::AlignCenter);

            if (!step.hit && step.replacedFrameIndex == row && step.evictedPage != -1)
            {
                cell->setBackground(QColor(c.replaceBg));
                cell->setForeground(QColor(c.replaceText));
            }
            else if (step.hit)
            {
                cell->setBackground(QColor(c.hitBg));
                cell->setForeground(QColor(c.hitText));
            }
            else
            {
                cell->setBackground(QColor(c.faultBg));
                cell->setForeground(QColor(c.faultText));
            }

            frameTable->setItem(row, column, cell);
        }

        resultsTable->setItem(column, 0, new QTableWidgetItem(QString::number(step.timeStep)));
        resultsTable->setItem(column, 1, new QTableWidgetItem(QString::number(step.requestedPage)));

        auto *resultCell = new QTableWidgetItem(step.hit ? "Hit" : "Fault");
        resultCell->setBackground(QColor(step.hit ? c.hitBg : c.faultBg));
        resultCell->setForeground(QColor(step.hit ? c.hitText : c.faultText));
        resultsTable->setItem(column, 2, resultCell);

        resultsTable->setItem(
            column, 3,
            new QTableWidgetItem(step.evictedPage == -1 ? "-" : QString::number(step.evictedPage))
        );

        resultsTable->setItem(
            column, 4,
            new QTableWidgetItem(QString::fromStdString(step.explanation))
        );
    }

    const int frameRowHeight = 36;
    const int frameHeaderHeight = frameTable->horizontalHeader()->height() > 0
        ? frameTable->horizontalHeader()->height()
        : 38;
    frameTable->setFixedHeight(frameHeaderHeight + frameCount * frameRowHeight + 4);
    resultsTable->resizeRowsToContents();
}
