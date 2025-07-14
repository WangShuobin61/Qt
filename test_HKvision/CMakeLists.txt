cmake_minimum_required(VERSION 3.19)
# 项目名称只能定义一次（删除第二次project调用）
project(test_HKvision LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 自动处理Qt功能
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件（确保安装路径正确）
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets)  # 添加Gui模块

# 使用项目名称作为目标名称
qt_add_executable(test_HKvision
    WIN32
    # 列出所有源文件/头文件/UI/资源
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    res.qrc  # 添加资源文件
    MvCamera.cpp  # 添加相机源文件
    MvCamera.h    # 添加相机头文件
)

target_link_libraries(test_HKvision PRIVATE
    Qt6::Core
    Qt6::Gui      # 添加Gui模块
    Qt6::Widgets
)

# 使用绝对路径添加相机SDK（按您提供的路径）
target_include_directories(test_HKvision PRIVATE
    "D:/astu/Qt/test_HKvision/MVS/include"
)

target_link_directories(test_HKvision PRIVATE
    "D:/astu/Qt/test_HKvision/MVS/lib"
)

target_link_libraries(test_HKvision PRIVATE
    HCNetSDK  # 链接相机库
    # 可能需要的其他依赖
    # MvCameraControl
)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "D:/astu/Qt/test_HKvision/build/Desktop_Qt_6_9_0_MinGW_64_bit-Debug/bin")

# 安装规则（可选）
include(GNUInstallDirs)
install(TARGETS test_HKvision
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# 部署脚本（可选）
qt_generate_deploy_app_script(
    TARGET test_HKvision
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
