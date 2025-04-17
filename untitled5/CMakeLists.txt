cmake_minimum_required(VERSION 3.19)

# 设置CMake生成器
set(CMAKE_GENERATOR "Ninja")
set(CMAKE_PREFIX_PATH "D:/Qt/6.9.0/mingw_64/lib/cmake")

project(untitled5 LANGUAGES CXX)

# 变量设置要在project()之后
set(CMAKE_PREFIX_PATH "D:/Qt/6.9.0/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)


qt_standard_project_setup()

qt_add_executable(untitled5
    WIN32
    main.cpp
    widget.cpp
    widget.h
    widget.ui
)

target_link_libraries(untitled5 PRIVATE Qt6::Core Qt6::Widgets)

include(GNUInstallDirs)

install(TARGETS untitled5
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET untitled5
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
