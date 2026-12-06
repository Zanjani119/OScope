#include "SystemInformationPage.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QStorageInfo>
#include <QSysInfo>
#include <QByteArray>

#include <sys/types.h>
#include <sys/sysctl.h>

#include <cstdint>

namespace
{
    QFrame *createInfoCard(
        const QString &title,
        QGridLayout **infoLayout)
    {
        QFrame *card = new QFrame;
        card->setObjectName("infoCard");

        QVBoxLayout *layout = new QVBoxLayout(card);
        layout->setContentsMargins(20, 18, 20, 20);
        layout->setSpacing(14);

        QLabel *heading = new QLabel(title);
        heading->setObjectName("sectionTitle");

        layout->addWidget(heading);

        *infoLayout = new QGridLayout;
        (*infoLayout)->setHorizontalSpacing(24);
        (*infoLayout)->setVerticalSpacing(12);

        layout->addLayout(*infoLayout);
        layout->addStretch();

        return card;
    }

    void addInfoRow(
        QGridLayout *layout,
        int row,
        const QString &label,
        const QString &value)
    {
        QLabel *name = new QLabel(label);
        name->setObjectName("mutedText");

        QLabel *valueLabel = new QLabel(
            value.isEmpty() ? "Not available" : value
        );
        valueLabel->setObjectName("infoValue");
        valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
        valueLabel->setWordWrap(true);

        layout->addWidget(name, row, 0);
        layout->addWidget(valueLabel, row, 1);
    }
}

SystemInformationPage::SystemInformationPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    QScrollArea *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *content = new QWidget;
    content->setObjectName("scrollContent");

    QGridLayout *grid = new QGridLayout(content);
    grid->setContentsMargins(0, 0, 10, 0);
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(14);

    // Hardware
    QGridLayout *hardwareLayout = nullptr;
    QFrame *hardwareCard = createInfoCard("Hardware", &hardwareLayout);

    addInfoRow(hardwareLayout, 0, "Model", getSystemValue("hw.model"));

    QString processor = getSystemValue("machdep.cpu.brand_string");
    if (processor.isEmpty())
        processor = "Apple Silicon";

    addInfoRow(hardwareLayout, 1, "Processor", processor);
    addInfoRow(hardwareLayout, 2, "Physical CPU cores", getSystemNumber("hw.physicalcpu"));

    QString logicalCores = getSystemNumber("hw.logicalcpu");
    if (logicalCores.isEmpty())
        logicalCores = getSystemNumber("hw.ncpu");

    addInfoRow(hardwareLayout, 3, "Logical CPU cores", logicalCores);
    addInfoRow(
        hardwareLayout,
        4,
        "Installed memory",
        formatBytes(getSystemNumber("hw.memsize").toULongLong())
    );

    // Operating System
    QGridLayout *osLayout = nullptr;
    QFrame *osCard = createInfoCard("Operating System", &osLayout);

    addInfoRow(osLayout, 0, "Operating system", QSysInfo::prettyProductName());
    addInfoRow(osLayout, 1, "OS version", QSysInfo::productVersion());
    addInfoRow(osLayout, 2, "Kernel", QSysInfo::kernelType());
    addInfoRow(osLayout, 3, "Kernel version", QSysInfo::kernelVersion());
    addInfoRow(osLayout, 4, "Architecture", QSysInfo::currentCpuArchitecture());
    addInfoRow(osLayout, 5, "Computer name", QSysInfo::machineHostName());

    // Storage
    QGridLayout *storageLayout = nullptr;
    QFrame *storageCard = createInfoCard("Storage", &storageLayout);

    QStorageInfo storage(QStorageInfo::root());
    storage.refresh();

    QString totalStorage = "Not available";
    QString availableStorage = "Not available";
    QString usedStorage = "Not available";
    QString filesystem = "Not available";

    if (storage.isValid() && storage.isReady())
    {
        totalStorage = formatBytes(storage.bytesTotal());
        availableStorage = formatBytes(storage.bytesAvailable());

        qint64 used = storage.bytesTotal() - storage.bytesAvailable();
        if (used >= 0)
            usedStorage = formatBytes(used);

        filesystem = QString::fromUtf8(storage.fileSystemType());
    }

    addInfoRow(storageLayout, 0, "Total capacity", totalStorage);
    addInfoRow(storageLayout, 1, "Used space", usedStorage);
    addInfoRow(storageLayout, 2, "Available space", availableStorage);
    addInfoRow(storageLayout, 3, "File system", filesystem);

    grid->addWidget(hardwareCard, 0, 0);
    grid->addWidget(osCard, 0, 1);
    grid->addWidget(storageCard, 1, 0);

    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    grid->setRowStretch(2, 1);

    scrollArea->setWidget(content);
    mainLayout->addWidget(scrollArea, 1);
}

QString SystemInformationPage::getSystemValue(const char *key) const
{
    size_t size = 0;

    if (sysctlbyname(key, nullptr, &size, nullptr, 0) != 0)
        return {};

    QByteArray buffer(static_cast<int>(size), '\0');

    if (sysctlbyname(key, buffer.data(), &size, nullptr, 0) != 0)
        return {};

    buffer.resize(static_cast<int>(size));

    while (!buffer.isEmpty() && buffer.back() == '\0')
        buffer.chop(1);

    return QString::fromUtf8(buffer);
}

QString SystemInformationPage::getSystemNumber(const char *key) const
{
    uint64_t value = 0;
    size_t size = sizeof(value);

    if (sysctlbyname(key, &value, &size, nullptr, 0) != 0)
        return {};

    return QString::number(static_cast<qulonglong>(value));
}

QString SystemInformationPage::formatBytes(quint64 bytes) const
{
    if (bytes == 0)
        return "Not available";

    double gb = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);
    return QString::number(gb, 'f', 2) + " GB";
}
