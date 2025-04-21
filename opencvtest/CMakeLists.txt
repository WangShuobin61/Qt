cmake_minimum_required(VERSION 3.19)
project(OpencvTest LANGUAGES CXX)

# 查找OpenCV库
find_package(OpenCV REQUIRED)

# 查找 Qt6 的 Core、Widgets 和 Charts 组件
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts)

qt_standard_project_setup()

qt_add_executable(OpencvTest
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    widget.ui
)

# 链接 Qt6 的 Core、Widgets 和 Charts 组件
target_link_libraries(OpencvTest
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Charts
        ${OpenCV_LIBS}
)

include(GNUInstallDirs)

install(TARGETS OpencvTest
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET OpencvTest
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
