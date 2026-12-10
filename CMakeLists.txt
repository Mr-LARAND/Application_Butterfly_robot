cmake_minimum_required(VERSION 3.16)

project(ButterflyRobot VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматическая генерация мета-объектов Qt (сигналы, слоты, ресурсы)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Поиск библиотек Qt6 и OpenCV в системе
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort)
find_package(OpenCV REQUIRED)

set(PROJECT_HEADERS
    include/core/TelemetryData.h
    include/gui/MainWindow.h
    include/gui/VisionWidget.h
    include/gui/TelemetryWidget.h
    include/gui/LogsWidget.h
    include/gui/AlgorithmMenu.h
    include/workers/CameraWorker.h
    include/workers/SerialWorker.h
)

set(PROJECT_SOURCES
    src/main.cpp
    src/gui/MainWindow.cpp
    src/gui/VisionWidget.cpp
    src/gui/TelemetryWidget.cpp
    src/gui/LogsWidget.cpp
    src/gui/AlgorithmMenu.cpp
    src/workers/CameraWorker.cpp
    src/workers/SerialWorker.cpp
)

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

# Подключаем папку include/ и заголовки OpenCV
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

# Линкуем модули Qt6 и OpenCV
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::SerialPort
    ${OpenCV_LIBS}
)