
#ifndef SYSTEMMONITOR_H
#define SYSTEMMONITOR_H

#include <QObject>
#include <memory>

#include "SystemStats.h"
#include "../platform/SystemInfoProvider.h"

class SystemMonitor : public QObject
{
    Q_OBJECT

public:
    explicit SystemMonitor(
        std::unique_ptr<SystemInfoProvider> provider,
        QObject *parent = nullptr
    );

    void refresh();

signals:
    void statsUpdated(const SystemStats &stats);

private:
    std::unique_ptr<SystemInfoProvider> provider;
};

#endif
