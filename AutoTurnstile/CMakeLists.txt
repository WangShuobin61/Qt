cmake_minimum_required(VERSION 3.19)
project(AutoTurnstile LANGUAGES CXX)

if(MSVC)
    # 使用Z7格式避免PDB锁定问题
    add_compile_options(/Z7)
    # 禁用最小重建（减少PDB冲突）
    add_compile_options(/Gm-)
    # 设置单独的PDB输出目录
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "Embedded")
endif()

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

qt_standard_project_setup()       # 标准项目设置

# 按目录组织源文件，使qt_add_executable更清晰
# 添加资源文件
set(RESOURCES resources.qrc)
set(BASEWIN_FILES
    src/basewin/basewindow.h src/basewin/basewindow.cpp
    src/basewin/map.h src/basewin/map.cpp
)
set(CAMERA_FILES
    src/camera/mvcamera.h src/camera/mvcamera.cpp
)
set(GUI_FILES
    src/gui/weather.h src/gui/weather.cpp
    src/gui/controllog.h src/gui/controllog.cpp
    src/gui/floatingwindows.h src/gui/floatingwindows.cpp
)
set(MEMBER_FILES
    src/member/turnstile.h src/member/turnstile.cpp
    src/member/database.h src/member/database.cpp
)
set(NETWORK_FILES
    src/network/networker.h src/network/networker.cpp
    src/network/networkworker.h src/network/networkworker.cpp
    src/network/loopthread.h src/network/loopthread.cpp
    src/network/tcp_server.h src/network/tcp_server.cpp
    src/network/t_client_connection.h src/network/t_client_connection.cpp
)
set(PAGE_FILES
    src/page/widget.h src/page/widget.cpp src/page/widget.ui
    src/page/index.h src/page/index.cpp
    src/page/manager.h src/page/manager.cpp
    src/page/control_records.h src/page/control_records.cpp
)

set(SPEECH_FILES
    src/speech/horn_control.h src/speech/horn_control.cpp
    src/speech/audio_broadcaster.h src/speech/audio_broadcaster.cpp
)

# 使用变量组织后的文件列表
qt_add_executable(AutoTurnstile
    WIN32 MACOSX_BUNDLE
    src/main.cpp 
    ${RESOURCES} ${BASEWIN_FILES} ${CAMERA_FILES} ${GUI_FILES} ${MEMBER_FILES} ${NETWORK_FILES} ${PAGE_FILES} ${SPEECH_FILES}
)

# 包含头文件目录，这样编译器才能找到.h文件
target_include_directories(AutoTurnstile PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    src/basewin src/camera src/network src/gui src/member src/page src/speech
)

#添加HCNetSDK的库目录
target_link_directories(AutoTurnstile PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bin")

# 链接库文件
target_link_libraries(AutoTurnstile
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        HCNetSDK
        Qt6::Charts
        Qt6::Sql
        Qt6::Network
        winmm.lib
)

# 安装目标
install(TARGETS AutoTurnstile
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# 生成部署应用脚本
qt_generate_deploy_app_script(
    TARGET AutoTurnstile
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
# 安装部署应用脚本
install(SCRIPT ${deploy_script})


