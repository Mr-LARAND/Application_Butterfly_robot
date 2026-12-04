#pragma once

#include <QWidget>
#include <QLabel>
#include "communication/TelemetryData.h"

class TelemetryWidget : public QWidget {
    Q_OBJECT

public:
    explicit TelemetryWidget(QWidget* parent = nullptr);
    void resetValues();

public slots:
    // Слот вызывается при каждом новом пакете от SerialWorker
    void updateTelemetry(const TelemetryData& data);

private:
    QLabel* ballPosLabel;
    QLabel* angleLabel;
    QLabel* motorSpeedLabel;
    QLabel* controlSignalLabel;
};