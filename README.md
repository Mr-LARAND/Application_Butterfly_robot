# Butterfly Robot Control

Кроссплатформенное десктопное приложение (Linux / Windows) для управления эталонным роботом «Бабочка», мониторинга его состояния в реальном времени и сбора экспериментальных данных.

## Основные возможности

- **Выбор алгоритма стабилизации** — переключение режимов управления (PID, LQR, SMC, ручной режим) и настройка коэффициентов регулятора (`Kp`, `Ki`, `Kd`) через выпадающее меню (`≡`).
- **Компьютерное зрение (OpenCV)** — захват и отображение видеопотока с камеры в реальном времени в отдельном фоновом потоке.
- **Панель телеметрии** — вывод обратной связи от контроллера (угол рамы «бабочки», позиция шарика, скорость мотора, управляющий сигнал).
- **Логирование и экспорт** — отображение системных событий в консоли и запись срезов телеметрии в `.csv` за заданный пользователем интервал времени.

## Стек технологий

- **Язык:** C++17
- **GUI и многопоточность:** Qt 6 (`Core`, `Gui`, `Widgets`, `SerialPort`)
- **Компьютерное зрение:** OpenCV 4
- **Сборка:** CMake 3.16+

## Архитектура и UML-диаграмма классов

Приложение разделено на три слоя:
1. **GUI (`include/gui`, `src/gui`)** — 5 визуальных классов, работающих в главном потоке.
2. **Workers (`include/workers`, `src/workers`)** — 2 фоновых обработчика (`CameraWorker`, `SerialWorker`), вынесенных в отдельные потоки `QThread` по паттерну Worker-Object.
3. **Core (`include/core`)** — структура передачи данных `TelemetryData` (DTO), зарегистрированная в мета-системе Qt для потокобезопасного обмена.

`MainWindow` выступает посредником (Mediator): компонует виджеты, управляет жизненным циклом потоков и маршрутизирует сигналы между компонентами.

```mermaid
classDiagram
    direction TB

    class MainWindow {
        -VisionWidget* visionWidget
        -TelemetryWidget* telemetryWidget
        -LogsWidget* logsWidget
        -AlgorithmMenu* algoMenu
        -QPushButton* menuButton
        -QThread* cameraThread
        -QThread* serialThread
        -CameraWorker* cameraWorker
        -SerialWorker* serialWorker
        +MainWindow(QWidget* parent)
        +~MainWindow()
        -setupUi() void
        -setupConnections() void
        -toggleAlgorithmMenu() void
    }

    class VisionWidget {
        -QImage currentFrame
        -double currentFps
        +VisionWidget(QWidget* parent)
        +updateFrame(QImage frame) void
        #paintEvent(QPaintEvent* event) void
    }

    class TelemetryWidget {
        -QLabel* ballPosLabel
        -QLabel* angleLabel
        -QLabel* motorSpeedLabel
        -QLabel* controlSignalLabel
        +TelemetryWidget(QWidget* parent)
        +updateTelemetry(TelemetryData data) void
        +resetValues() void
    }

    class LogsWidget {
        -QPlainTextEdit* logConsole
        -QPushButton* recordButton
        -QSpinBox* periodSpinBox
        -QFile logFile
        -bool isRecording
        +LogsWidget(QWidget* parent)
        +appendMessage(QString msg) void
        +writeTelemetryRow(TelemetryData data) void
        +startRecording(int seconds) void
        +stopRecording() void
    }

    class AlgorithmMenu {
        -QComboBox* algoSelector
        -QDoubleSpinBox* kpSpin
        -QDoubleSpinBox* kiSpin
        -QDoubleSpinBox* kdSpin
        -QPushButton* applyButton
        +AlgorithmMenu(QWidget* parent)
        +algorithmApplied(int algoId, double kp, double ki, double kd) void
    }

    class CameraWorker {
        -VideoCapture capture
        -QTimer* captureTimer
        -bool isRunning
        +CameraWorker(QObject* parent)
        +startCamera(int deviceId) void
        +stopCamera() void
        -processNextFrame() void
        +frameReady(QImage frame) void
        +ballCoordsDetected(double x, double y) void
        +statusMessage(QString msg) void
    }

    class SerialWorker {
        -QSerialPort* serialPort
        -QByteArray readBuffer
        +SerialWorker(QObject* parent)
        +connectPort(QString portName, int baudRate) bool
        +disconnectPort() void
        +sendAlgorithmCommand(int algoId, double kp, double ki, double kd) void
        -onReadyRead() void
        +telemetryReceived(TelemetryData data) void
        +statusMessage(QString msg) void
    }

    class TelemetryData {
        <<struct>>
        +qint64 timestamp
        +double butterflyAngle
        +double ballPosition
        +double motorVelocity
        +double controlEffort
    }

    MainWindow *-- VisionWidget : содержит
    MainWindow *-- LogsWidget : содержит
    MainWindow *-- TelemetryWidget : содержит
    MainWindow *-- AlgorithmMenu : открывает по кнопке
    MainWindow *-- CameraWorker : управляет в QThread
    MainWindow *-- SerialWorker : управляет в QThread

    CameraWorker ..> VisionWidget : frameReady()
    CameraWorker ..> LogsWidget : statusMessage()
    SerialWorker ..> TelemetryWidget : telemetryReceived()
    SerialWorker ..> LogsWidget : telemetryReceived() / statusMessage()
    AlgorithmMenu ..> SerialWorker : algorithmApplied()
    SerialWorker ..> TelemetryData : формирует
    TelemetryWidget ..> TelemetryData : отображает
    LogsWidget ..> TelemetryData : сохраняет в CSV
```

## Структура проекта

```text
Butterfly_robot/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── core/
│   │   └── TelemetryData.h         # Структура данных телеметрии
│   ├── gui/
│   │   ├── MainWindow.h            # Главное окно и маршрутизация сигналов
│   │   ├── VisionWidget.h          # Виджет отрисовки видеопотока
│   │   ├── TelemetryWidget.h       # Панель показаний телеметрии
│   │   ├── LogsWidget.h            # Консоль событий и запись CSV-логов
│   │   └── AlgorithmMenu.h         # Меню выбора алгоритма и коэффициентов
│   └── workers/
│       ├── CameraWorker.h          # Фоновый захват и обработка кадров OpenCV
│       └── SerialWorker.h          # Фоновый обмен данными по Serial-порту
└── src/
    ├── main.cpp                    # Точка входа, регистрация TelemetryData
    ├── gui/
    │   ├── MainWindow.cpp
    │   ├── VisionWidget.cpp
    │   ├── TelemetryWidget.cpp
    │   ├── LogsWidget.cpp
    │   └── AlgorithmMenu.cpp
    └── workers/
        ├── CameraWorker.cpp
        └── SerialWorker.cpp
```

## Протокол обмена по Serial

Обмен с контроллером робота построен на строковом CSV-протоколе (разделитель строк — `\n`):

- **Входящая телеметрия (Робот → ПК):**
  ```text
  <butterflyAngle>,<ballPosition>,<motorVelocity>,<controlEffort>\n
  ```
  Пример: `12.45,-3.10,1.82,0.450\n`

- **Команда смены алгоритма (ПК → Робот):**
  ```text
  ALGO,<algoId>,<kp>,<ki>,<kd>\n
  ```
  Пример: `ALGO,0,1.200,0.050,0.080\n`

- **Формат сохраняемого CSV-лога (`telemetry_YYYYMMDD_HHMMSS.csv`):**
  ```csv
  timestamp,butterflyAngle,ballPosition,motorVelocity,controlEffort
  ```

## Сборка и запуск

### Ubuntu / Debian Linux

1. Установите компилятор, CMake, OpenCV и модули Qt 6:
   ```bash
   sudo apt update
   sudo apt install build-essential cmake libopencv-dev qt6-base-dev qt6-serialport-dev
   ```

2. Соберите проект:
   ```bash
   cmake -B build
   cmake --build build -j$(nproc)
   ```

3. Запустите приложение:
   ```bash
   ./build/ButterflyRobot
   ```

### Windows

1. Установите Qt 6 (с модулем `Qt Serial Port`), OpenCV для Windows и CMake.
2. При конфигурации укажите пути к библиотекам через `CMAKE_PREFIX_PATH`:
   ```powershell
   cmake -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64;C:/opencv/build"
   cmake --build build --config Release
   ```
