cmake_minimum_required(VERSION 3.19)
project(Seetaface_CmakeClient LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

qt_standard_project_setup()

qt_add_executable(Seetaface_CmakeClient
    WIN32 MACOSX_BUNDLE
    main.cpp
    faceattendence.cpp
    faceattendence.h
    faceattendence.ui
    image.qrc
)

target_link_libraries(Seetaface_CmakeClient
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
)

target_include_directories(Seetaface_CmakeClient PRIVATE "D:/Apps/opencv/opencv-build/install/include")

file(GLOB OPENCV_LIBS "D:/Apps/opencv/opencv-build/lib/libopencv_*.a")

target_link_libraries(Seetaface_CmakeClient PRIVATE ${OPENCV_LIBS})

include(GNUInstallDirs)

install(TARGETS Seetaface_CmakeClient
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Seetaface_CmakeClient
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
