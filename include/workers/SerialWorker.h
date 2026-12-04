#pragma once

#include <QObject>
#include <QSerialPort>
#include <QByteArray>
#include "communication/TelemetryData.h"

class SerialWorker : public QObject {
    Q_OBJECT

public:
    explicit SerialWorker(QObject* parent = nullptr);

public slots:
    bool connectPort(const QString& portName, int baudRate = 115200);
    void disconnectPort();
    void sendAlgorithmCommand(int algoId, double kp, double ki, double kd);

signals:
    void telemetryReceived(const TelemetryData& data);
    void statusMessage(const QString& msg);

private slots:
    void onReadyRead();

private:
    QSerialPort* serialPort;
    QByteArray readBuffer;
};