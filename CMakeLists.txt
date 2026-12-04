cmake_minimum_required(VERSION 3.19 FATAL_ERROR)

project(Butterfly_robot VERSION 1.0.0 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Butterfly_robot
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/gui/MainWindow.cpp
    include/gui/MainWindow.h
)

# Указываем папку include для поиска заголовочных файлов (например, #include "gui/MainWindow.h")
target_include_directories(Butterfly_robot PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Указываем папку src, так как mainwindow.ui лежит именно там
set_target_properties(Butterfly_robot PROPERTIES
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(Butterfly_robot
    PRIVATE
        Qt::Core
        Qt::Widgets
)

include(GNUInstallDirs)

install(TARGETS Butterfly_robot
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Butterfly_robot
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})