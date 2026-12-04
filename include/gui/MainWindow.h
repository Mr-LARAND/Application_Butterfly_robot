#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QThread>

#include "gui/VisionWidget.h"
#include "gui/TelemetryWidget.h"
#include "gui/LogsWidget.h"
#include "gui/AlgorithmMenu.h"
#include "workers/CameraWorker.h"
#include "workers/SerialWorker.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    // Открывает всплывающее окно выбора алгоритма по клику на кнопку с тремя штрихами
    void toggleAlgorithmMenu();

private:
    void setupUi();
    void setupConnections();

    VisionWidget* visionWidget;
    TelemetryWidget* telemetryWidget;
    LogsWidget* logsWidget;
    AlgorithmMenu* algoMenu;
    QPushButton* menuButton; // Кнопка с тремя штрихами

    // Фоновые потоки и рабочие объекты
    QThread* cameraThread;
    QThread* serialThread;
    CameraWorker* cameraWorker;
    SerialWorker* serialWorker;
};