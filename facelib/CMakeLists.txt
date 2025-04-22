cmake_minimum_required(VERSION 3.19)
project(facelib LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(facelib
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(facelib
    PRIVATE
        Qt::Core
        Qt::Widgets
)

target_include_directories(facelib PRIVATE "D:/Apps/opencv/opencv-build/install/include")

file(GLOB OPENCV_LIBS "D:/Apps/opencv/opencv-build/lib/libopencv_*.a")
target_link_libraries(facelib PRIVATE ${OPENCV_LIBS})

include(GNUInstallDirs)

install(TARGETS facelib
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET facelib
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
