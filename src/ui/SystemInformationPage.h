
#ifndef SYSTEMINFORMATIONPAGE_H
#define SYSTEMINFORMATIONPAGE_H

#include <QWidget>
#include <QString>

class SystemInformationPage : public QWidget
{
    Q_OBJECT

public:
    explicit SystemInformationPage(QWidget *parent = nullptr);

private:
    QString getHardwareModel() const;
    QString getProcessorName() const;
    QString getPhysicalCoreCount() const;
    QString getLogicalCoreCount() const;
    QString getInstalledMemory() const;
    QString formatBytes(quint64 bytes) const;
};

#endif
