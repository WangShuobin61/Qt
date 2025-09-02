cmake_minimum_required(VERSION 3.19)
project(AutoTurnstile LANGUAGES CXX)

#查找Qt
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts Sql Network)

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
    resources.qrc
)

qt_standard_project_setup()       # 标准项目设置

qt_add_executable(AutoTurnstile
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.h widget.cpp widget.ui
    mvcamera.h mvcamera.cpp
    resources.qrc
    index.h index.cpp
    manager.h manager.cpp
    basewindow.h basewindow.cpp
    turnstile.h turnstile.cpp
    database.h database.cpp
    networker.h networker.cpp
    networkworker.h networkworker.cpp
    map.h map.cpp
    weather.h weather.cpp
    controllog.h controllog.cpp
    loopthread.h loopthread.cpp
    floatingwindows.h floatingwindows.cpp
    tcp_server.h tcp_server.cpp
    t_client_connection.h t_client_connection.cpp
)

#添加HCNetSDK的库目录
target_link_directories(AutoTurnstile PRIVATE "D:/astu/Qt/AutoTurnstile/bin")

# 链接库文件
target_link_libraries(AutoTurnstile
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        HCNetSDK
        Qt6::Charts
        Qt6::Sql
        Qt6::Network
)

# #确保构建时复制DLL到输出目录（关键步骤）
# add_custom_command(TARGET AutoTurnstile POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     "D:/astu/Qt/AutoTurnstile/bin/HCNetSDK.dll"
#     $<TARGET_FILE_DIR:AutoTurnstile>
# )

#include(GNUInstallDirs)       # 包含GNU安装目录

# 安装目标
install(TARGETS AutoTurnstile
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
# # 安装资源文件
# install(DIRECTORY resources/
#     DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/AutoTurnstile
# )
# # 安装Qt插件
# install(DIRECTORY ${Qt6_DIR}/plugins/
#     DESTINATION ${CMAKE_INSTALL_PREFIX}/plugins
#     FILES_MATCHING PATTERN "*.dll"
# )
# # 安装Qt翻译文件
# install(DIRECTORY ${Qt6_DIR}/translations/
#     DESTINATION ${CMAKE_INSTALL_PREFIX}/translations
# )
# 生成部署应用脚本
qt_generate_deploy_app_script(
    TARGET AutoTurnstile
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
# 安装部署应用脚本
install(SCRIPT ${deploy_script})


