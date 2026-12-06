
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
    QString getSystemValue(const char *key) const;
    QString getSystemNumber(const char *key) const;
    QString formatBytes(quint64 bytes) const;
};

#endif
