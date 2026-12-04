#pragma once

#include <QtGlobal>
#include <QMetaType>

struct TelemetryData {
    qint64 timestamp = 0;          // Время в мс
    double butterflyAngle = 0.0;   // Угол поворота рамы "бабочки" (град / рад)
    double ballPosition = 0.0;     // Положение шарика на дуге (мм / см)
    double motorVelocity = 0.0;    // Скорость мотора (об/мин)
    double controlEffort = 0.0;    // Текущий управляющий сигнал (ток / момент)
};

// Позволяет передавать TelemetryData через сигналы и слоты между потоками QThread
Q_DECLARE_METATYPE(TelemetryData)