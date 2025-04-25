cmake_minimum_required(VERSION 3.19)
project(Seetaface_CmakeServer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network Sql)

qt_standard_project_setup()

qt_add_executable(Seetaface_CmakeServer
    WIN32 MACOSX_BUNDLE
    main.cpp
    attendancewin.cpp
    attendancewin.h
    attendancewin.ui
    selectwin.h selectwin.cpp
    registerwin.h registerwin.cpp
    qfaceobject.h qfaceobject.cpp
    registerwin.ui
    selectwin.ui
)

target_link_libraries(Seetaface_CmakeServer
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::Sql
)

target_include_directories(Seetaface_CmakeServer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    "D:/Apps/opencv/opencv-build/install/include"
    "D:/Apps/SeetaFace6/include")

file(GLOB OPENCV_LIBS "D:/Apps/opencv/opencv-build/lib/libopencv_*.a")
file(GLOB SEETAFACE_LIBS "D:/Apps/SeetaFace6/lib/*.a")

target_link_libraries(Seetaface_CmakeServer PRIVATE ${OPENCV_LIBS} ${SEETAFACE_LIBS})

include(GNUInstallDirs)

install(TARGETS Seetaface_CmakeServer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Seetaface_CmakeServer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
