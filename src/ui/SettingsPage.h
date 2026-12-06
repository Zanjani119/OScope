#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QWidget>

class QComboBox;
class QPushButton;
class QLabel;

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(QWidget *parent = nullptr);

signals:
    void refreshIntervalChanged(int interval);
    void monitoringToggled(bool enabled);

private:
    QComboBox *refreshInterval;
    QComboBox *themeSelector;
    QPushButton *monitoringButton;
    QLabel *monitoringStatus;

    bool monitoringEnabled = true;

    void updateMonitoringUI();
};

#endif
