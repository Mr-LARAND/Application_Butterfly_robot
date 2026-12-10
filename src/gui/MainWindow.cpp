#include "gui/MainWindow.h"

#include "gui/AlgorithmMenu.h"
#include "gui/LogsWidget.h"
#include "gui/TelemetryWidget.h"
#include "gui/VisionWidget.h"
#include "workers/CameraWorker.h"
#include "workers/SerialWorker.h"

#include <QHBoxLayout>
#include <QMetaObject>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Butterfly Robot Control");
    resize(1100, 680);

    // 1. Создаем визуальные виджеты
    visionWidget    = new VisionWidget(this);
    logsWidget      = new LogsWidget(this);
    telemetryWidget = new TelemetryWidget(this);
    algoMenu        = new AlgorithmMenu(this);
    menuButton      = new QPushButton("≡", this);

    // 2. Создаем фоновые потоки и воркеры (строго без parent для воркеров)
    cameraThread = new QThread(this);
    serialThread = new QThread(this);
    cameraWorker = new CameraWorker();
    serialWorker = new SerialWorker();

    cameraWorker->moveToThread(cameraThread);
    serialWorker->moveToThread(serialThread);

    setupUi();
    setupConnections();

    // 3. Запускаем фоновые потоки
    cameraThread->start();
    serialThread->start();

    logsWidget->appendMessage("Приложение инициализировано");
}

MainWindow::~MainWindow()
{
    if (cameraThread->isRunning()) {
        QMetaObject::invokeMethod(cameraWorker, &CameraWorker::stopCamera,
                                  Qt::BlockingQueuedConnection);
        cameraThread->quit();
        cameraThread->wait();
    }

    if (serialThread->isRunning()) {
        QMetaObject::invokeMethod(serialWorker, &SerialWorker::disconnectPort,
                                  Qt::BlockingQueuedConnection);
        serialThread->quit();
        serialThread->wait();
    }
}

void MainWindow::setupUi()
{
    auto* central = new QWidget(this);
    setCentralWidget(central);

    // Кнопка "три штриха" в правом верхнем углу
    menuButton->setFixedSize(40, 40);
    menuButton->setToolTip("Выбор алгоритма управления");

    // Левая колонка: OpenCV сверху (3 части высоты), LOGS снизу (1 часть)
    auto* leftColumn = new QVBoxLayout();
    leftColumn->addWidget(visionWidget, 3);
    leftColumn->addWidget(logsWidget, 1);

    // Правая узкая колонка для кнопки меню сверху
    auto* menuColumn = new QVBoxLayout();
    menuColumn->addWidget(menuButton);
    menuColumn->addStretch();

    // Главная горизонтальная раскладка окна
    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->addLayout(leftColumn, 3);
    rootLayout->addWidget(telemetryWidget, 2);
    rootLayout->addLayout(menuColumn, 0);
}

void MainWindow::setupConnections()
{
    // Кнопка меню выбора алгоритмов
    connect(menuButton, &QPushButton::clicked, this, &MainWindow::toggleAlgorithmMenu);

    // Автозапуск камеры #0 при старте потока и очистка памяти при завершении
    connect(cameraThread, &QThread::started, cameraWorker, [this]() {
        cameraWorker->startCamera(0);
    });
    connect(cameraThread, &QThread::finished, cameraWorker, &QObject::deleteLater);
    connect(serialThread, &QThread::finished, serialWorker, &QObject::deleteLater);

    // Камера -> видеопоток и консоль логов
    connect(cameraWorker, &CameraWorker::frameReady,
            visionWidget, &VisionWidget::updateFrame);
    connect(cameraWorker, &CameraWorker::statusMessage,
            logsWidget, &LogsWidget::appendMessage);

    // Serial -> панель телеметрии, запись CSV и консоль логов
    connect(serialWorker, &SerialWorker::telemetryReceived,
            telemetryWidget, &TelemetryWidget::updateTelemetry);
    connect(serialWorker, &SerialWorker::telemetryReceived,
            logsWidget, &LogsWidget::writeTelemetryRow);
    connect(serialWorker, &SerialWorker::statusMessage,
            logsWidget, &LogsWidget::appendMessage);

    // Меню алгоритмов -> отправка команды в SerialWorker
    connect(algoMenu, &AlgorithmMenu::algorithmApplied,
            serialWorker, &SerialWorker::sendAlgorithmCommand);
}

void MainWindow::toggleAlgorithmMenu()
{
    if (algoMenu->isVisible()) {
        algoMenu->hide();
    } else {
        const QPoint pos = menuButton->mapToGlobal(
            QPoint(-algoMenu->width() + menuButton->width(), menuButton->height() + 4)
        );
        algoMenu->move(pos);
        algoMenu->show();
    }
}