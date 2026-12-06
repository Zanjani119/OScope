
#include "SystemMonitor.h"

#include <utility>

SystemMonitor::SystemMonitor(
    std::unique_ptr<SystemInfoProvider> provider,
    QObject *parent
)
    : QObject(parent),
      provider(std::move(provider))
{
}

void SystemMonitor::refresh()
{
    if (!provider)
        return;

    SystemStats stats = provider->getSystemStats();

    emit statsUpdated(stats);
}
