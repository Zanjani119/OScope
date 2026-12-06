#ifndef TELEMETRYGRAPH_H
#define TELEMETRYGRAPH_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QColor>
#include <QPointF>

class TelemetryGraph : public QWidget
{
    Q_OBJECT

public:
    enum class Mode
    {
        Detailed,
        Compact
    };

    enum class ScaleMode
    {
        Percentage,
        ThroughputMBps
    };

    enum class AccentRole
    {
        Blue,
        Green,
        Purple,
        Amber,
        Cyan
    };

    struct Series
    {
        QString label;
        AccentRole accent;
        QVector<double> values;
    };

    explicit TelemetryGraph(Mode mode = Mode::Detailed,
                            ScaleMode scaleMode = ScaleMode::Percentage,
                            QWidget *parent = nullptr);

    void setSeries(const QVector<Series> &newSeries);
    void setSingleSeries(const QString &label,
                         AccentRole accent,
                         const QVector<double> &values);

    void setCapacity(int maxSamples);
    void setTimeWindowSeconds(int seconds);
    void setUseSubCardBackground(bool subCard);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QColor resolveAccent(AccentRole role) const;
    double computeNiceMax() const;
    QString formatYLabel(double value, double maxVal) const;
    QString formatHoverValue(double value) const;
    QString formatTimeOffset(int secondsAgo) const;

    Mode graphMode;
    ScaleMode graphScale;
    QVector<Series> seriesList;
    int capacity = 60;
    int timeWindowSeconds = 60;
    bool useSubCardBg = false;

    bool hovering = false;
    QPointF hoverPos;
};

class StorageRingChart : public QWidget
{
    Q_OBJECT

public:
    explicit StorageRingChart(QWidget *parent = nullptr);

    void setUsage(double percent, double usedGB, double totalGB);
    void setCompact(bool isCompact);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double usagePercent = 0.0;
    double usedSpaceGB = 0.0;
    double totalSpaceGB = 0.0;
    bool compactMode = false;
};

#endif
