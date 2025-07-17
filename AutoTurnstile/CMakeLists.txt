cmake_minimum_required(VERSION 3.19)
project(AutoTurnstile LANGUAGES CXX)

# #设置 ROS2 路径
# set(ROS2_ROOT "D:/Apps/ros2-windows") # 修改为实际路径

# set(AMENT_PREFIX_PATH ${ROS2_ROOT})
# set(CMAKE_PREFIX_PATH "${ROS2_ROOT};${CMAKE_PREFIX_PATH}")
# set(ament_cmake_DIR "\${ROS2_ROOT}/share/ament_cmake/cmake")
# set(rclcpp_DIR "\${ROS2_ROOT}/share/rclcpp/cmake")

# # 配置包搜索策略
# set(CMAKE_FIND_PACKAGE_PREFER_CONFIG ON) # 优先使用配置模式
# set(CMAKE_SKIP_INSTALL_RPATH OFF)

# # 必须包含的目录
# include_directories(
#     "${ROS2_ROOT}/include"
#     "${ROS2_ROOT}/include/rosidl_runtime_c"
#     "${ROS2_ROOT}/include/rcutils"
# )

# # 查找 ROS2 包
# find_package(ament_cmake_core REQUIRED)
# find_package(ament_cmake REQUIRED CONFIG)
# find_package(ament_cmake_core REQUIRED)
# find_package(rclcpp REQUIRED CONFIG)
# find_package(std_msgs REQUIRED CONFIG)

#查找Qt
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts Sql)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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


# # ROS2依赖导出
# ament_export_dependencies(rclcpp std_msgs)
# ament_package()


#添加HCNetSDK的库目录
target_link_directories(AutoTurnstile PRIVATE "D:/astu/Qt/AutoTurnstile/bin")
# 链接库文件
target_link_libraries(AutoTurnstile
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Charts
        Qt6::Sql
        HCNetSDK
        # rclcpp::rclcpp
        # std_msgs::std_msgs
)


#确保构建时复制DLL到输出目录（关键步骤）
add_custom_command(TARGET AutoTurnstile POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "D:/astu/Qt/AutoTurnstile/bin/HCNetSDK.dll"
    $<TARGET_FILE_DIR:AutoTurnstile>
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


