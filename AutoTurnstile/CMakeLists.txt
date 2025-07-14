cmake_minimum_required(VERSION 3.19)
project(AutoTurnstile LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts Sql)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)       # 自动处理moc
set(CMAKE_AUTORCC ON)       # 自动处理资源文件
set(CMAKE_AUTOUIC ON)       # 自动处理UI文件

# 添加资源文件
set(RESOURCES
    resources.qrc
)

qt_standard_project_setup()

qt_add_executable(AutoTurnstile
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    index.h index.cpp
    manager.h manager.cpp
    basewindow.h basewindow.cpp
    turnstile.h turnstile.cpp
    resources.qrc
    database.h database.cpp

    map.h map.cpp
    img.qrc
    weather.h weather.cpp
    mvcamera.h mvcamera.cpp
)

target_link_libraries(AutoTurnstile
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Charts
        Qt6::Sql
)

include(GNUInstallDirs)

install(TARGETS AutoTurnstile
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET AutoTurnstile
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
