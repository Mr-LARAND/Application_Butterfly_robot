#include "workers/SerialWorker.h"

#include <QDateTime>
#include <QSerialPort>

SerialWorker::SerialWorker(QObject* parent)
    : QObject(parent)
{
    serialPort = new QSerialPort(this);
    connect(serialPort, &QSerialPort::readyRead, this, &SerialWorker::onReadyRead);
}

bool SerialWorker::connectPort(const QString& portName, int baudRate)
{
    if (serialPort->isOpen()) {
        serialPort->close();
    }

    serialPort->setPortName(portName);
    serialPort->setBaudRate(baudRate);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if (!serialPort->open(QIODevice::ReadWrite)) {
        emit statusMessage(QString("Ошибка открытия порта %1: %2")
                               .arg(portName, serialPort->errorString()));
        return false;
    }

    emit statusMessage(QString("Подключено к %1 (%2 бод)").arg(portName).arg(baudRate));
    return true;
}

void SerialWorker::disconnectPort()
{
    if (serialPort->isOpen()) {
        serialPort->close();
        emit statusMessage("Последовательный порт закрыт");
    }
}

void SerialWorker::sendAlgorithmCommand(int algoId, double kp, double ki, double kd)
{
    const QString cmd = QString("CMD,%1,%2,%3,%4\n")
                            .arg(algoId)
                            .arg(kp, 0, 'f', 3)
                            .arg(ki, 0, 'f', 3)
                            .arg(kd, 0, 'f', 3);

    if (!serialPort->isOpen()) {
        emit statusMessage("Порт не подключен. Команда сформирована (тест): " + cmd.trimmed());
        return;
    }

    serialPort->write(cmd.toUtf8());
    emit statusMessage("Отправлена команда: " + cmd.trimmed());
}

void SerialWorker::onReadyRead()
{
    readBuffer.append(serialPort->readAll());

    while (readBuffer.contains('\n')) {
        const int newlineIdx = readBuffer.indexOf('\n');
        const QByteArray line = readBuffer.left(newlineIdx).trimmed();
        readBuffer.remove(0, newlineIdx + 1);

        const QList<QByteArray> parts = line.split(',');
        if (parts.size() != 4) {
            continue;
        }

        bool ok1 = false, ok2 = false, ok3 = false, ok4 = false;
        TelemetryData data;
        data.timestamp      = QDateTime::currentMSecsSinceEpoch();
        data.butterflyAngle = parts[0].toDouble(&ok1);
        data.ballPosition   = parts[1].toDouble(&ok2);
        data.motorVelocity  = parts[2].toDouble(&ok3);
        data.controlEffort  = parts[3].toDouble(&ok4);

        if (ok1 && ok2 && ok3 && ok4) {
            emit telemetryReceived(data);
        }
    }
}