# ROS2端音频接收与播放实现

下面提供一个ROS2 C++节点的代码示例，用于接收来自UDP 6650端口的音频数据并播放。这个实现使用了ROS2的节点架构、Boost库处理UDP通信，以及PortAudio库进行音频播放。

## 代码实现

### 1. 创建package.xml文件

```xml
<?xml version="1.0"?>
<?xml-model href="http://download.ros.org/schema/package_format3.xsd" schematypens="http://www.w3.org/2001/XMLSchema"?>
<package format="3">
  <name>audio_receiver</name>
  <version>0.0.0</version>
  <description>ROS2 node to receive and play audio from UDP port 6650</description>
  <maintainer email="user@example.com">User</maintainer>
  <license>Apache License 2.0</license>

  <buildtool_depend>ament_cmake</buildtool_depend>
  <depend>rclcpp</depend>
  <depend>std_msgs</depend>

  <test_depend>ament_lint_auto</test_depend>
  <test_depend>ament_lint_common</test_depend>

  <export>
    <build_type>ament_cmake</build_type>
  </export>
</package>
```

### 2. 创建CMakeLists.txt文件

```cmake
cmake_minimum_required(VERSION 3.8)
project(audio_receiver)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# 查找PortAudio库
find_package(PkgConfig REQUIRED)
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)

# 查找Boost库
find_package(Boost REQUIRED COMPONENTS system)

include_directories(
  include
  ${PORTAUDIO_INCLUDE_DIRS}
  ${Boost_INCLUDE_DIRS}
)

add_executable(audio_receiver_node src/audio_receiver_node.cpp)

target_link_libraries(audio_receiver_node
  ${rclcpp_LIBRARIES}
  ${PORTAUDIO_LIBRARIES}
  ${Boost_LIBRARIES}
)

ament_target_dependencies(audio_receiver_node
  rclcpp
  std_msgs
)

install(TARGETS
  audio_receiver_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
```

### 3. 创建音频接收节点代码

```cpp
#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include <boost/asio.hpp>
#include <portaudio.h>
#include <vector>
#include <mutex>

using boost::asio::ip::udp;

class AudioReceiverNode : public rclcpp::Node
{
public:
    AudioReceiverNode() : Node("audio_receiver_node")
    {
        // 初始化PortAudio
        PaError err = Pa_Initialize();
        if (err != paNoError) {
            RCLCPP_ERROR(this->get_logger(), "PortAudio初始化失败: %s", Pa_GetErrorText(err));
            throw std::runtime_error("Failed to initialize PortAudio");
        }

        // 配置音频流参数
        outputParameters.device = Pa_GetDefaultOutputDevice();
        if (outputParameters.device == paNoDevice) {
            RCLCPP_ERROR(this->get_logger(), "找不到默认输出设备");
            throw std::runtime_error("No default output device found");
        }

        outputParameters.channelCount = 1;                  // 单声道
        outputParameters.sampleFormat = paInt16;            // 16位整数
        outputParameters.suggestedLatency = Pa_GetDeviceInfo(outputParameters.device)->defaultLowOutputLatency;
        outputParameters.hostApiSpecificStreamInfo = nullptr;

        // 打开音频流
        err = Pa_OpenStream(
            &stream,
            nullptr,                  // 无输入
            &outputParameters,
            16000,                    // 采样率
            1024,                     // 缓冲区大小
            paClipOff,                // 不使用自动裁剪
            AudioCallback,            // 回调函数
            this                      // 用户数据
        );

        if (err != paNoError) {
            RCLCPP_ERROR(this->get_logger(), "无法打开音频流: %s", Pa_GetErrorText(err));
            throw std::runtime_error("Failed to open audio stream");
        }

        // 启动音频流
        err = Pa_StartStream(stream);
        if (err != paNoError) {
            RCLCPP_ERROR(this->get_logger(), "无法启动音频流: %s", Pa_GetErrorText(err));
            throw std::runtime_error("Failed to start audio stream");
        }

        // 启动UDP接收线程
        startUdpReceiver();

        RCLCPP_INFO(this->get_logger(), "音频接收节点已启动，监听UDP端口6650...");
    }

    ~AudioReceiverNode()
    {
        // 停止UDP接收
        stopUdpReceiver = true;
        if (udpThread.joinable()) {
            udpThread.join();
        }

        // 停止并关闭音频流
        PaError err = Pa_StopStream(stream);
        if (err != paNoError) {
            RCLCPP_ERROR(this->get_logger(), "无法停止音频流: %s", Pa_GetErrorText(err));
        }

        err = Pa_CloseStream(stream);
        if (err != paNoError) {
            RCLCPP_ERROR(this->get_logger(), "无法关闭音频流: %s", Pa_GetErrorText(err));
        }

        // 终止PortAudio
        Pa_Terminate();

        RCLCPP_INFO(this->get_logger(), "音频接收节点已关闭");
    }

private:
    // UDP接收线程函数
    void udpReceiverThread()
    {
        try {
            boost::asio::io_service io_service;
            udp::socket socket(io_service, udp::endpoint(udp::v4(), 6650));

            char data[4096]; // 接收缓冲区
            udp::endpoint sender_endpoint;

            while (rclcpp::ok() && !stopUdpReceiver) {
                // 接收数据
                size_t len = socket.receive_from(
                    boost::asio::buffer(data, sizeof(data)), sender_endpoint);

                // 复制接收到的数据到音频缓冲区
                std::lock_guard<std::mutex> lock(audioBufferMutex);
                audioBuffer.insert(audioBuffer.end(), data, data + len);
            }
        } catch (std::exception& e) {
            RCLCPP_ERROR(this->get_logger(), "UDP接收错误: %s", e.what());
        }
    }

    // 启动UDP接收线程
    void startUdpReceiver()
    {
        stopUdpReceiver = false;
        udpThread = std::thread(&AudioReceiverNode::udpReceiverThread, this);
    }

    // 音频回调函数
    static int AudioCallback(const void* inputBuffer, void* outputBuffer,
                           unsigned long framesPerBuffer,
                           const PaStreamCallbackTimeInfo* timeInfo,
                           PaStreamCallbackFlags statusFlags,
                           void* userData)
    {
        AudioReceiverNode* node = static_cast<AudioReceiverNode*>(userData);
        int16_t* out = static_cast<int16_t*>(outputBuffer);
        
        // 填充输出缓冲区
        std::lock_guard<std::mutex> lock(node->audioBufferMutex);
        
        unsigned long framesToCopy = std::min(
            framesPerBuffer,
            static_cast<unsigned long>(node->audioBuffer.size() / sizeof(int16_t))
        );
        
        // 复制可用的音频数据
        if (framesToCopy > 0) {
            std::memcpy(out, node->audioBuffer.data(), framesToCopy * sizeof(int16_t));
            node->audioBuffer.erase(
                node->audioBuffer.begin(), 
                node->audioBuffer.begin() + framesToCopy * sizeof(int16_t)
            );
        }
        
        // 如果没有足够的数据，填充静默
        for (unsigned long i = framesToCopy; i < framesPerBuffer; i++) {
            out[i] = 0;
        }
        
        return paContinue;
    }

    // 成员变量
    PaStream* stream;
    PaStreamParameters outputParameters;
    std::vector<uint8_t> audioBuffer;
    std::mutex audioBufferMutex;
    std::thread udpThread;
    std::atomic<bool> stopUdpReceiver{false};
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    
    try {
        auto node = std::make_shared<AudioReceiverNode>();
        rclcpp::spin(node);
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }
    
    rclcpp::shutdown();
    return 0;
}
```

### 4. 创建include目录和头文件

```cpp
#ifndef AUDIO_RECEIVER_NODE_HPP
#define AUDIO_RECEIVER_NODE_HPP

#include <rclcpp/rclcpp.hpp>

class AudioReceiverNode : public rclcpp::Node
{
public:
    AudioReceiverNode();
    ~AudioReceiverNode();

private:
    // 私有成员和方法在此声明
};

#endif // AUDIO_RECEIVER_NODE_HPP
```

## 代码说明

1. **整体架构**：
   - 该节点使用ROS2的C++ API创建
   - 采用Boost.Asio库处理UDP数据接收
   - 使用PortAudio库进行音频播放

2. **核心功能**：
   - 在构造函数中初始化PortAudio和音频流
   - 创建单独的线程用于UDP数据接收
   - 通过回调函数将接收到的音频数据输出到音频设备

3. **音频参数**：
   - 采样率：16kHz（与发送端保持一致）
   - 声道：单声道
   - 采样位深：16位整数
   - 缓冲区大小：1024帧

4. **线程安全**：
   - 使用互斥锁保护音频缓冲区，确保多线程安全访问
   - 使用原子变量控制UDP接收线程的停止

## 使用说明

1. **安装依赖**：
   ```bash
   sudo apt-get install libportaudio2 libportaudio-dev
   sudo apt-get install libboost-all-dev
   ```

2. **编译包**：
   ```bash
   cd d:\astu\qt\autoturnstile\ros2_audio_receiver
   colcon build
   ```

3. **运行节点**：
   ```bash
   source install/setup.bash
   ros2 run audio_receiver audio_receiver_node
   ```

## 注意事项

1. 确保PortAudio库正确安装在树莓派上
2. 运行节点时需要有足够的权限访问音频设备
3. 代码中的音频参数（采样率、声道数、位深）必须与发送端保持一致
4. 如果需要调整音频延迟或缓冲，可以修改代码中的缓冲区大小参数
5. 在网络不稳定的环境下，UDP可能会丢包，导致音频偶尔卡顿

## 可能的扩展功能

1. 添加音频电平监测和增益控制
2. 实现自动增益控制(AGC)功能
3. 添加网络抖动缓冲，减少音频卡顿
4. 增加错误检测和日志记录功能
5. 添加参数服务器支持，允许动态调整音频参数

这个代码示例提供了一个完整的ROS2节点实现，可以在树莓派上运行，监听UDP 6650端口，并播放接收到的音频数据。