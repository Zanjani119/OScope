#ifndef PAGEREPLACEMENTWIDGET_H
#define PAGEREPLACEMENTWIDGET_H

#include <QWidget>
#include "../../memory/MemorySimulator.h"

class QLineEdit;
class QComboBox;
class QSpinBox;
class QTableWidget;
class QLabel;
class QPushButton;

class PageReplacementWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PageReplacementWidget(QWidget *parent = nullptr);

private:
    QLineEdit *referenceInput;
    QSpinBox *frameSelector;
    QComboBox *algorithmSelector;

    QTableWidget *frameTable;
    QTableWidget *resultsTable;

    QLabel *faultValue;
    QLabel *hitValue;
    QLabel *hitRatioValue;
    QLabel *faultRatioValue;
    QLabel *statusLabel;

    QPushButton *runButton;

    bool hasResult = false;
    int lastFrameCount = 0;
    MemorySimulationResult lastResult;

    void runSimulation();
    void renderResults();
    void randomizeReferenceString();
};

#endif
