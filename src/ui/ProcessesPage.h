#ifndef PROCESSESPAGE_H
#define PROCESSESPAGE_H

#include <QWidget>
#include <vector>

#include "../monitoring/processes/ProcessInfo.h"

class QLabel;
class QLineEdit;
class QTableWidget;

class ProcessesPage : public QWidget
{
    Q_OBJECT

public:
    explicit ProcessesPage(QWidget *parent = nullptr);

public slots:
    void updateProcesses(const std::vector<ProcessInfo> &processes);

private:
    void filterProcesses();

    QLabel *processCountLabel;
    QLineEdit *searchInput;
    QTableWidget *processTable;

    std::vector<ProcessInfo> currentProcesses;
};

#endif
