#pragma once

#include <QWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QFile>
#include "communication/TelemetryData.h"

class LogsWidget : public QWidget {
    Q_OBJECT

public:
    explicit LogsWidget(QWidget* parent = nullptr);
    void startRecording(int durationSeconds);
    void stopRecording();

public slots:
    // Вывод текстового сообщения в нижнюю консоль
    void appendMessage(const QString& msg);
    // Запись строки телеметрии в файл (если запись активна)
    void writeTelemetryRow(const TelemetryData& data);

private:
    QPlainTextEdit* logConsole;
    QPushButton* recordButton;
    QSpinBox* periodSpinBox; // Период записи в секундах
    QFile logFile;
    bool isRecording = false;
};