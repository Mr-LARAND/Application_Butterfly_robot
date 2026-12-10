![Qt 6](https://blog.skillfactory.ru/glossary/qt/)  ![Cmake 3.16]([https://blog.skillfactory.ru/glossary/qt/](https://ru.wikipedia.org/wiki/%D0%A4%D0%B0%D0%B9%D0%BB:Cmake.jpg))
![C++ 17]([https://blog.skillfactory.ru/glossary/qt/](https://www.pinterest.com/pin/776308054532487477/))  ![Qt 6](https://blog.skillfactory.ru/glossary/qt/)

# Butterfly Robot Control 1.0.0-beta

Кроссплатформенное десктопное приложение для управления эталонным роботом «Бабочка», мониторинга его состояния в реальном времени и сбора экспериментальных данных.

## Основные возможности

- **Выбор алгоритма стабилизации** — переключение режимов управления (PID, ручной режим и т.д.) и настройка коэффициентов ПИД-регулятора (`Kp`, `Ki`, `Kd`).
- **Компьютерное зрение (OpenCV)** — захват и отображение видеопотока с камеры в реальном времени в отдельном фоновом потоке.
- **Панель телеметрии** — вывод обратной связи от контроллера (угол рамы «бабочки», позиция шарика, скорость мотора, управляющий сигнал и т.п.).
- **Логирование и экспорт** — отображение системных событий в консоли и запись срезов телеметрии в `.csv` за заданный пользователем интервал времени.

## Стек технологий

- **Язык:** C++17
- **GUI и многопоточность:** Qt 6 (`Core`, `Gui`, `Widgets`, `SerialPort`)
- **Компьютерное зрение:** OpenCV 4
- **Сборка:** CMake 3.16+

## Архитектура

Приложение разделено на три слоя:
1. **GUI (`include/gui`, `src/gui`)** — 5 визуальных классов, работающих в главном потоке.
2. **Workers (`include/workers`, `src/workers`)** — 2 фоновых обработчика (`CameraWorker`, `SerialWorker`), вынесенных в отдельные потоки `QThread` по паттерну Worker-Object.
3. **Core (`include/core`)** — структура передачи данных `TelemetryData`, зарегистрированная в мета-системе Qt для потокобезопасного обмена.

`MainWindow` выступает посредником (Mediator): компонует виджеты, управляет жизненным циклом потоков и маршрутизирует сигналы между компонентами.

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

### Приложение находится в разработке и будет совершенствоваться!
