#include "SettingsPage.h"
#include "Theme.h"

#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QSettings>

SettingsPage::SettingsPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("pageRoot");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    // Appearance section
    QFrame *appearanceCard = new QFrame;
    appearanceCard->setObjectName("card");

    QVBoxLayout *appearanceLayout = new QVBoxLayout(appearanceCard);
    appearanceLayout->setContentsMargins(20, 18, 20, 18);
    appearanceLayout->setSpacing(14);

    QLabel *appearanceTitle = new QLabel("Appearance");
    appearanceTitle->setObjectName("sectionTitle");

    QLabel *themeLabel = new QLabel("Color theme");
    themeLabel->setObjectName("mutedText");

    themeSelector = new QComboBox;
    themeSelector->addItem("Dark", true);
    themeSelector->addItem("Light", false);
    themeSelector->setMinimumWidth(130);
    themeSelector->setCurrentIndex(ThemeManager::instance().isDark() ? 0 : 1);

    connect(themeSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int index) {
        bool dark = themeSelector->itemData(index).toBool();
        ThemeManager::instance().setDark(dark);
    });

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, [this](bool isDark) {
        int targetIndex = isDark ? 0 : 1;
        if (themeSelector->currentIndex() != targetIndex)
        {
            themeSelector->blockSignals(true);
            themeSelector->setCurrentIndex(targetIndex);
            themeSelector->blockSignals(false);
        }
    });

    QHBoxLayout *themeRow = new QHBoxLayout;
    themeRow->addWidget(themeLabel);
    themeRow->addStretch();
    themeRow->addWidget(themeSelector);

    appearanceLayout->addWidget(appearanceTitle);
    appearanceLayout->addLayout(themeRow);

    // Monitoring section
    QFrame *monitoringCard = new QFrame;
    monitoringCard->setObjectName("card");

    QVBoxLayout *monitoringLayout = new QVBoxLayout(monitoringCard);
    monitoringLayout->setContentsMargins(20, 18, 20, 18);
    monitoringLayout->setSpacing(14);

    QLabel *monitoringTitle = new QLabel("Monitoring");
    monitoringTitle->setObjectName("sectionTitle");

    QLabel *intervalLabel = new QLabel("Refresh interval");
    intervalLabel->setObjectName("mutedText");

    refreshInterval = new QComboBox;
    refreshInterval->addItem("1 second", 1000);
    refreshInterval->addItem("2 seconds", 2000);
    refreshInterval->addItem("5 seconds", 5000);
    refreshInterval->setMinimumWidth(130);

    QSettings settings("OScope", "OScope");
    int savedInterval = settings.value("monitoring/refreshInterval", 1000).toInt();
    int savedIndex = refreshInterval->findData(savedInterval);
    refreshInterval->setCurrentIndex(savedIndex >= 0 ? savedIndex : 0);

    connect(
        refreshInterval,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        [this](int index) {
            int interval = refreshInterval->itemData(index).toInt();
            QSettings s("OScope", "OScope");
            s.setValue("monitoring/refreshInterval", interval);
            emit refreshIntervalChanged(interval);
        }
    );

    QHBoxLayout *intervalRow = new QHBoxLayout;
    intervalRow->addWidget(intervalLabel);
    intervalRow->addStretch();
    intervalRow->addWidget(refreshInterval);

    monitoringStatus = new QLabel;
    monitoringStatus->setObjectName("mutedText");

    monitoringButton = new QPushButton;
    monitoringButton->setCursor(Qt::PointingHandCursor);

    connect(monitoringButton, &QPushButton::clicked, this, [this]() {
        monitoringEnabled = !monitoringEnabled;
        updateMonitoringUI();
        emit monitoringToggled(monitoringEnabled);
    });

    QHBoxLayout *monitoringRow = new QHBoxLayout;
    monitoringRow->addWidget(monitoringStatus);
    monitoringRow->addStretch();
    monitoringRow->addWidget(monitoringButton);

    monitoringLayout->addWidget(monitoringTitle);
    monitoringLayout->addLayout(intervalRow);
    monitoringLayout->addLayout(monitoringRow);

    // About section
    QFrame *aboutCard = new QFrame;
    aboutCard->setObjectName("card");

    QVBoxLayout *aboutLayout = new QVBoxLayout(aboutCard);
    aboutLayout->setContentsMargins(20, 18, 20, 18);
    aboutLayout->setSpacing(8);

    QLabel *aboutTitle = new QLabel("About");
    aboutTitle->setObjectName("sectionTitle");

    QLabel *appName = new QLabel("OScope");
    appName->setObjectName("infoValue");

    QLabel *version = new QLabel(QString("Version %1").arg(OSCOPE_VERSION));
    version->setObjectName("mutedText");

    QLabel *platform = new QLabel("Platform: macOS");
    platform->setObjectName("mutedText");

    aboutLayout->addWidget(aboutTitle);
    aboutLayout->addWidget(appName);
    aboutLayout->addWidget(version);
    aboutLayout->addWidget(platform);

    mainLayout->addWidget(appearanceCard);
    mainLayout->addWidget(monitoringCard);
    mainLayout->addWidget(aboutCard);
    mainLayout->addStretch();

    updateMonitoringUI();
}

void SettingsPage::updateMonitoringUI()
{
    if (monitoringEnabled)
    {
        monitoringStatus->setText("Monitoring active");
        monitoringButton->setText("Pause monitoring");
    }
    else
    {
        monitoringStatus->setText("Monitoring paused");
        monitoringButton->setText("Resume monitoring");
    }
}
