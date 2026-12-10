#include "gui/LogsWidget.h"

#include <QDateTime>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextStream>
#include <QTimer>
#include <QVBoxLayout>

LogsWidget::LogsWidget(QWidget* parent)
    : QWidget(parent)
    , isRecording(false)
{
    logConsole = new QPlainTextEdit(this);
    logConsole->setReadOnly(true);
    logConsole->setMaximumBlockCount(500); // Ограничиваем буфер, чтобы не съесть ОЗУ

    periodSpinBox = new QSpinBox(this);
    periodSpinBox->setRange(1, 3600);
    periodSpinBox->setValue(10);
    periodSpinBox->setSuffix(" сек");

    recordButton = new QPushButton("Записать лог", this);

    auto* controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(new QLabel("Период записи:", this));
    controlsLayout->addWidget(periodSpinBox);
    controlsLayout->addWidget(recordButton);
    controlsLayout->addStretch();

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(controlsLayout);
    mainLayout->addWidget(logConsole);

    connect(recordButton, &QPushButton::clicked, this, [this]() {
        if (isRecording) {
            stopRecording();
        } else {
            startRecording(periodSpinBox->value());
        }
    });
}

void LogsWidget::appendMessage(const QString& msg)
{
    const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
    logConsole->appendPlainText(QString("[%1] %2").arg(timeStr, msg));
}

void LogsWidget::writeTelemetryRow(const TelemetryData& data)
{
    if (!isRecording || !logFile.isOpen()) {
        return;
    }

    QTextStream out(&logFile);
    out << data.timestamp << ","
        << data.butterflyAngle << ","
        << data.ballPosition << ","
        << data.motorVelocity << ","
        << data.controlEffort << "\n";
}

void LogsWidget::startRecording(int seconds)
{
    if (isRecording) {
        return;
    }

    const QString fileName = QString("telemetry_%1.csv")
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"));

    logFile.setFileName(fileName);
    if (!logFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        appendMessage("Ошибка: не удалось создать файл " + fileName);
        return;
    }

    // Записываем шапку CSV
    QTextStream out(&logFile);
    out << "timestamp,butterflyAngle,ballPosition,motorVelocity,controlEffort\n";

    isRecording = true;
    recordButton->setText("Остановить запись");
    periodSpinBox->setEnabled(false);
    appendMessage(QString("Запись телеметрии запущена (%1 сек) -> %2").arg(seconds).arg(fileName));

    // Автоматическая остановка по истечении указанного периода
    QTimer::singleShot(seconds * 1000, this, [this]() {
        if (isRecording) {
            stopRecording();
        }
    });
}

void LogsWidget::stopRecording()
{
    if (!isRecording) {
        return;
    }

    isRecording = false;
    if (logFile.isOpen()) {
        logFile.close();
    }

    recordButton->setText("Записать лог");
    periodSpinBox->setEnabled(true);
    appendMessage("Запись телеметрии завершена. Файл сохранен: " + logFile.fileName());
}