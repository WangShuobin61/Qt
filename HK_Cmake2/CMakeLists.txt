cmake_minimum_required(VERSION 3.19)
project(HK_Cmake2 LANGUAGES CXX)

#查找Qt
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

set(CMAKE_CXX_STANDARD 17)       # 设置C++标准为17
set(CMAKE_CXX_STANDARD_REQUIRED ON)       # 强制要求C++标准为17

set(CMAKE_AUTOMOC ON)       # 自动处理moc
set(CMAKE_AUTORCC ON)       # 自动处理资源文件
set(CMAKE_AUTOUIC ON)       # 自动处理UI文件

# 添加头文件和库路径
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/MVS/include)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/MVS/lib)

# 添加资源文件
set(RESOURCES
    res.qrc
)

qt_standard_project_setup()       # 标准项目设置

qt_add_executable(HK_Cmake2
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    res.qrc
    mvcamera.h mvcamera.cpp
)

#添加HCNetSDK的库目录
target_link_directories(HK_Cmake2 PRIVATE "D:/astu/Qt/HK_Cmake2/bin")

target_link_libraries(HK_Cmake2
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::Network
        HCNetSDK
)

#include(GNUInstallDirs)

install(TARGETS HK_Cmake2
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

## 安装资源文件
# install(DIRECTORY resources/
#     DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/HK_Cmake2
# )
## 安装Qt插件
# install(DIRECTORY ${Qt6_DIR}/plugins/
#     DESTINATION ${CMAKE_INSTALL_PREFIX}/plugins
#     FILES_MATCHING PATTERN "*.dll"
# )
## 安装Qt翻译文件
# install(DIRECTORY ${Qt6_DIR}/translations/
#     DESTINATION ${CMAKE_INSTALL_PREFIX}/translations
# )

qt_generate_deploy_app_script(
    TARGET HK_Cmake2
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
