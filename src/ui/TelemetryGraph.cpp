#include "TelemetryGraph.h"
#include "Theme.h"

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QFont>
#include <QFontMetrics>
#include <algorithm>
#include <cmath>

TelemetryGraph::TelemetryGraph(Mode mode,
                               ScaleMode scaleMode,
                               QWidget *parent)
    : QWidget(parent),
      graphMode(mode),
      graphScale(scaleMode)
{
    if (graphMode == Mode::Detailed)
    {
        setMinimumHeight(210);
        setMouseTracking(true);
    }
    else
    {
        setMinimumHeight(54);
        setMaximumHeight(68);
    }

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, [this]() { update(); });
}

void TelemetryGraph::setSeries(const QVector<Series> &newSeries)
{
    seriesList = newSeries;
    update();
}

void TelemetryGraph::setSingleSeries(const QString &label,
                                     AccentRole accent,
                                     const QVector<double> &values)
{
    Series s;
    s.label = label;
    s.accent = accent;
    s.values = values;
    seriesList = { s };
    update();
}

void TelemetryGraph::setCapacity(int maxSamples)
{
    capacity = std::max(2, maxSamples);
    update();
}

void TelemetryGraph::setTimeWindowSeconds(int seconds)
{
    timeWindowSeconds = std::max(1, seconds);
    update();
}

void TelemetryGraph::setUseSubCardBackground(bool subCard)
{
    useSubCardBg = subCard;
    update();
}

void TelemetryGraph::mouseMoveEvent(QMouseEvent *event)
{
    if (graphMode == Mode::Detailed)
    {
        hovering = true;
        hoverPos = event->position();
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void TelemetryGraph::leaveEvent(QEvent *event)
{
    if (hovering)
    {
        hovering = false;
        update();
    }
    QWidget::leaveEvent(event);
}

QColor TelemetryGraph::resolveAccent(AccentRole role) const
{
    const ThemeColors &c = ThemeManager::instance().colors();
    switch (role)
    {
        case AccentRole::Blue:   return QColor(c.accentBlue);
        case AccentRole::Green:  return QColor(c.accentGreen);
        case AccentRole::Purple: return QColor(c.accentPurple);
        case AccentRole::Amber:  return QColor(c.accentAmber);
        case AccentRole::Cyan:   return QColor(c.accentCyan);
    }
    return QColor(c.accentBlue);
}

double TelemetryGraph::computeNiceMax() const
{
    if (graphScale == ScaleMode::Percentage)
        return 100.0;

    double peak = 0.0;
    for (const Series &s : seriesList)
    {
        for (double v : s.values)
            peak = std::max(peak, v);
    }

    if (peak <= 0.05) return 0.1;
    if (peak <= 0.25) return 0.5;
    if (peak <= 0.8)  return 1.0;

    double magnitude = std::pow(10.0, std::floor(std::log10(peak)));
    double normalized = peak / magnitude;

    double step = 1.0;
    if (normalized <= 1.0)      step = 1.0;
    else if (normalized <= 2.0) step = 2.0;
    else if (normalized <= 5.0) step = 5.0;
    else                        step = 10.0;

    return step * magnitude;
}

QString TelemetryGraph::formatYLabel(double value, double maxVal) const
{
    if (graphScale == ScaleMode::Percentage)
        return QString::number(qRound(value)) + "%";

    if (maxVal < 1.0)
    {
        double kbps = value * 1024.0;
        if (kbps < 1.0 && value > 0.0)
            return QString::number(kbps, 'f', 1) + " KB/s";
        return QString::number(qRound(kbps)) + " KB/s";
    }

    if (maxVal <= 5.0)
        return QString::number(value, 'f', 1) + " MB/s";

    return QString::number(qRound(value)) + " MB/s";
}

QString TelemetryGraph::formatHoverValue(double value) const
{
    if (graphScale == ScaleMode::Percentage)
        return QString::number(value, 'f', 1) + "%";

    if (value < 1.0)
        return QString::number(value * 1024.0, 'f', 1) + " KB/s";

    return QString::number(value, 'f', 2) + " MB/s";
}

QString TelemetryGraph::formatTimeOffset(int secondsAgo) const
{
    if (secondsAgo <= 0)
        return "Now";
    if (secondsAgo < 60)
        return QString("-%1s").arg(secondsAgo);
    if (secondsAgo < 3600)
        return QString("-%1m").arg(secondsAgo / 60);
    return QString("-%1h").arg(secondsAgo / 3600);
}

void TelemetryGraph::paintEvent(QPaintEvent *)
{
    const ThemeColors &c = ThemeManager::instance().colors();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QColor bgColor(useSubCardBg ? c.tableAltBg : c.cardBg);
    const QColor gridColor(c.gridLine);
    const QColor labelColor(c.textSecondary);
    const QColor primaryText(c.textPrimary);

    QPainterPath clipPath;
    clipPath.addRoundedRect(rect(), 6.0, 6.0);
    painter.fillPath(clipPath, bgColor);

    if (graphMode == Mode::Compact)
    {
        const QRectF area(6, 6, width() - 12, height() - 12);
        if (area.width() <= 4 || area.height() <= 4)
            return;

        // Subtle horizontal baseline and midline
        painter.setPen(QPen(gridColor, 1.0));
        painter.drawLine(QPointF(area.left(), area.top() + area.height() * 0.5),
                         QPointF(area.right(), area.top() + area.height() * 0.5));
        painter.drawLine(QPointF(area.left(), area.bottom()),
                         QPointF(area.right(), area.bottom()));

        const double maxVal = computeNiceMax();
        const int slotCount = std::max(2, capacity);

        for (const Series &s : seriesList)
        {
            const int count = s.values.size();
            if (count == 0)
                continue;

            const QColor strokeColor = resolveAccent(s.accent);
            const int visibleCount = std::min(count, slotCount);
            const int startIdx = count - visibleCount;
            const int offset = slotCount - visibleCount;

            QPainterPath path;
            QPointF lastPoint;

            for (int i = 0; i < visibleCount; ++i)
            {
                double x = area.left() + area.width() * (offset + i) / static_cast<double>(slotCount - 1);
                double norm = std::clamp(s.values[startIdx + i] / maxVal, 0.0, 1.0);
                double y = area.bottom() - norm * area.height();

                QPointF pt(x, y);
                if (i == 0)
                    path.moveTo(pt);
                else
                    path.lineTo(pt);
                lastPoint = pt;
            }

            if (visibleCount >= 2)
            {
                QPen pen(strokeColor, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
                painter.setPen(pen);
                painter.drawPath(path);
            }

            painter.setPen(Qt::NoPen);
            painter.setBrush(strokeColor);
            painter.drawEllipse(lastPoint, 3.0, 3.0);
        }
        return;
    }

    // Detailed mode
    QFont labelFont = painter.font();
    labelFont.setPointSize(10);
    painter.setFont(labelFont);

    const int left = (graphScale == ScaleMode::ThroughputMBps) ? 62 : 44;
    const int right = 14;
    const int top = (seriesList.size() > 1) ? 28 : 12;
    const int bottom = 26;

    QRectF area(left, top, width() - left - right, height() - top - bottom);
    if (area.width() <= 10 || area.height() <= 10)
        return;

    // Inline legend when multiple series exist
    if (seriesList.size() > 1)
    {
        double lx = area.left();
        QFontMetrics fm(labelFont);
        for (const Series &s : seriesList)
        {
            if (s.label.isEmpty())
                continue;

            QColor col = resolveAccent(s.accent);
            painter.setPen(Qt::NoPen);
            painter.setBrush(col);
            painter.drawEllipse(QPointF(lx + 4, 12), 4.0, 4.0);

            painter.setPen(primaryText);
            painter.drawText(QRectF(lx + 13, 4, 100, 16),
                             Qt::AlignLeft | Qt::AlignVCenter,
                             s.label);

            lx += 22 + fm.horizontalAdvance(s.label);
        }
    }

    const double maxVal = computeNiceMax();

    // Horizontal gridlines & Y-axis labels
    const int ySteps = 4;
    for (int i = 0; i <= ySteps; ++i)
    {
        double ratio = static_cast<double>(i) / ySteps;
        double y = area.top() + area.height() * ratio;
        double tickVal = maxVal * (1.0 - ratio);

        painter.setPen(QPen(gridColor, 1.0));
        painter.drawLine(QPointF(area.left(), y), QPointF(area.right(), y));

        painter.setPen(labelColor);
        painter.drawText(QRectF(0, y - 9, left - 8, 18),
                         Qt::AlignRight | Qt::AlignVCenter,
                         formatYLabel(tickVal, maxVal));
    }

    // Vertical gridlines & X-axis labels
    const int xSteps = 4;
    for (int i = 0; i <= xSteps; ++i)
    {
        double ratio = static_cast<double>(i) / xSteps;
        double x = area.left() + area.width() * ratio;

        if (i > 0 && i < xSteps)
        {
            painter.setPen(QPen(gridColor, 1.0));
            painter.drawLine(QPointF(x, area.top()), QPointF(x, area.bottom()));
        }

        int secsAgo = qRound(timeWindowSeconds * (1.0 - ratio));
        QString xText = formatTimeOffset(secsAgo);

        Qt::Alignment align = Qt::AlignHCenter | Qt::AlignTop;
        double textX = x - 24;
        double textW = 48;
        if (i == 0)
        {
            align = Qt::AlignLeft | Qt::AlignTop;
            textX = x;
        }
        else if (i == xSteps)
        {
            align = Qt::AlignRight | Qt::AlignTop;
            textX = x - 48;
        }

        painter.setPen(labelColor);
        painter.drawText(QRectF(textX, area.bottom() + 6, textW, 16), align, xText);
    }

    const int slotCount = std::max(2, capacity);

    // Determine hovered sample index (0..slotCount-1)
    int hoveredSlot = -1;
    if (hovering && area.contains(hoverPos))
    {
        double rel = (hoverPos.x() - area.left()) / area.width();
        hoveredSlot = std::clamp(qRound(rel * (slotCount - 1)), 0, slotCount - 1);
    }

    // Draw each series
    for (const Series &s : seriesList)
    {
        const int count = s.values.size();
        if (count == 0)
            continue;

        const QColor strokeColor = resolveAccent(s.accent);
        const int visibleCount = std::min(count, slotCount);
        const int startIdx = count - visibleCount;
        const int offset = slotCount - visibleCount;

        QPainterPath path;
        QPointF lastPoint;

        for (int i = 0; i < visibleCount; ++i)
        {
            double x = area.left() + area.width() * (offset + i) / static_cast<double>(slotCount - 1);
            double norm = std::clamp(s.values[startIdx + i] / maxVal, 0.0, 1.0);
            double y = area.bottom() - norm * area.height();

            QPointF pt(x, y);
            if (i == 0)
                path.moveTo(pt);
            else
                path.lineTo(pt);
            lastPoint = pt;
        }

        if (visibleCount >= 2)
        {
            QPen pen(strokeColor, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            painter.setPen(pen);
            painter.setBrush(Qt::NoBrush);
            painter.drawPath(path);
        }

        // Latest sample dot
        painter.setPen(Qt::NoPen);
        painter.setBrush(strokeColor);
        painter.drawEllipse(lastPoint, 3.5, 3.5);
    }

    // Draw hover hairline and readout
    if (hoveredSlot >= 0)
    {
        double hx = area.left() + area.width() * hoveredSlot / static_cast<double>(slotCount - 1);
        painter.setPen(QPen(labelColor, 1.0, Qt::DashLine));
        painter.drawLine(QPointF(hx, area.top()), QPointF(hx, area.bottom()));

        QStringList readoutParts;
        for (const Series &s : seriesList)
        {
            const int count = s.values.size();
            const int visibleCount = std::min(count, slotCount);
            const int startIdx = count - visibleCount;
            const int offset = slotCount - visibleCount;

            int idx = hoveredSlot - offset;
            if (idx >= 0 && idx < visibleCount)
            {
                double val = s.values[startIdx + idx];
                double norm = std::clamp(val / maxVal, 0.0, 1.0);
                double hy = area.bottom() - norm * area.height();

                QColor strokeColor = resolveAccent(s.accent);
                painter.setPen(QPen(bgColor, 2.0));
                painter.setBrush(strokeColor);
                painter.drawEllipse(QPointF(hx, hy), 4.5, 4.5);

                if (seriesList.size() > 1 && !s.label.isEmpty())
                    readoutParts << (s.label + ": " + formatHoverValue(val));
                else
                    readoutParts << formatHoverValue(val);
            }
        }

        if (!readoutParts.isEmpty())
        {
            QString text = readoutParts.join("   ");
            QFontMetrics fm(labelFont);
            int boxW = fm.horizontalAdvance(text) + 16;
            int boxH = 22;
            double boxX = hx + 10;
            if (boxX + boxW > area.right())
                boxX = hx - boxW - 10;
            double boxY = area.top() + 6;

            QRectF box(boxX, boxY, boxW, boxH);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(c.controlBg));
            painter.drawRoundedRect(box, 4.0, 4.0);

            painter.setPen(primaryText);
            painter.drawText(box, Qt::AlignCenter, text);
        }
    }
}

// ==================================================
// StorageRingChart
// ==================================================

StorageRingChart::StorageRingChart(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(140, 140);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, [this]() { update(); });
}

void StorageRingChart::setUsage(double percent, double usedGB, double totalGB)
{
    usagePercent = std::clamp(percent, 0.0, 100.0);
    usedSpaceGB = std::max(0.0, usedGB);
    totalSpaceGB = std::max(0.0, totalGB);
    update();
}

void StorageRingChart::setCompact(bool isCompact)
{
    compactMode = isCompact;
    if (compactMode)
    {
        setMinimumSize(58, 58);
        setMaximumSize(68, 68);
    }
    else
    {
        setMinimumSize(170, 170);
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    }
    update();
}

void StorageRingChart::paintEvent(QPaintEvent *)
{
    const ThemeColors &c = ThemeManager::instance().colors();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const double size = std::min(width(), height());
    const double strokeWidth = compactMode ? 7.0 : 14.0;
    const double margin = strokeWidth * 0.5 + 4.0;
    const double diameter = size - margin * 2.0;

    if (diameter <= 10.0)
        return;

    QRectF arcRect(
        (width() - diameter) * 0.5,
        (height() - diameter) * 0.5,
        diameter,
        diameter
    );

    // Track ring
    QPen trackPen(QColor(c.controlBg), strokeWidth, Qt::SolidLine, Qt::RoundCap);
    painter.setPen(trackPen);
    painter.setBrush(Qt::NoBrush);
    painter.drawArc(arcRect, 0, 360 * 16);

    // Active usage arc
    if (usagePercent > 0.0)
    {
        QPen activePen(QColor(c.accentPurple), strokeWidth, Qt::SolidLine, Qt::RoundCap);
        painter.setPen(activePen);
        int spanAngle = -qRound((usagePercent / 100.0) * 360.0 * 16.0);
        painter.drawArc(arcRect, 90 * 16, spanAngle);
    }

    if (!compactMode)
    {
        QFont valueFont = painter.font();
        valueFont.setPointSize(20);
        valueFont.setWeight(QFont::Bold);
        painter.setFont(valueFont);
        painter.setPen(QColor(c.textPrimary));

        painter.drawText(
            QRectF(arcRect.left(), arcRect.center().y() - 22, arcRect.width(), 26),
            Qt::AlignCenter,
            QString::number(usagePercent, 'f', 1) + "%"
        );

        QFont subFont = painter.font();
        subFont.setPointSize(10);
        subFont.setWeight(QFont::Normal);
        painter.setFont(subFont);
        painter.setPen(QColor(c.textSecondary));

        painter.drawText(
            QRectF(arcRect.left(), arcRect.center().y() + 6, arcRect.width(), 18),
            Qt::AlignCenter,
            QString("%1 / %2 GB")
                .arg(usedSpaceGB, 0, 'f', 0)
                .arg(totalSpaceGB, 0, 'f', 0)
        );
    }
}
