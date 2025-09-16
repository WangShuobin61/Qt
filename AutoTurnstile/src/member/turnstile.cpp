#include "turnstile.h"
#include "database.h"
#include <QDebug>
#include <qdebug.h>

/**
 * @brief 默认构造函数，初始化所有成员变量为安全默认值
 * @details
 * - 地理坐标设为(0.0, 0.0)表示未设置位置
 * - 网络和视频端口设为0表示未配置端口
 * - 字符串成员初始化为空字符串
 */
turnstile::turnstile()
    : deviceCode_(""),
      deviceName_(""),
      x_(0.0),
      y_(0.0),
      deviceIP_(""),
      devicePort_(0),
      videoIP_(""),
      videoPort_(0),
      remark_(""),
      creationTime_(QDateTime::currentDateTime()) ,
      weather_(""),
      temperature_(0.0),
      humidity_(0.0),
      windSpeed_(0.0),
      windDirection_("off"),
      visibility_(0),
      rainfall_(0.0),
      gateStatus_("off"),
      lightStatus_("off"),
      speakerStatus_("off"),
      enterCar_(0),
      logTime_(QDateTime::currentDateTime()) {}

// ================= 设备名称访问方法 =================
/**
 * @brief 获取设备名称
 * @return 当前设备名称字符串（如："西区主入口闸机-A"）
 */
QString turnstile::deviceName() const {
    return deviceName_;
}

/**
 * @brief 设置设备名称
 * @param name 新设备名称字符串
 * @note 名称建议包含位置和功能信息以便识别
 */
void turnstile::setDeviceName(const QString &name) {
    deviceName_ = name;  // 直接赋值（QString有隐式共享机制）
}


// ================= 地理坐标访问方法 =================
/**
 * @brief 获取y坐标
 * @return 当前纬度值（-90~90度）
 * @note 0.0表示未设置有效位置
 */
double turnstile::y() const {
    return y_;
}

/**
 * @brief 获取x坐标
 * @return 当前经度值（-180~180度）
 * @note 0.0表示未设置有效位置
 */
double turnstile::x() const {
    return x_;
}

/**
 * @brief 设置地理坐标
 * @param lat // y轴，原点为图片左下角，向上为正
 * @param lng // x轴，原点为图片左下角，向右为正
 * @throw 可添加参数验证（如范围检查）
 */
void turnstile::setGeoLocation(double y, double x) {
    y_ = y;   // y轴，原点为图片左下角，向上为正
    x_ = x;  // x轴，原点为图片左下角，向右为正
}

// ================= 网络配置访问方法 =================
/**
 * @brief 获取设备通信IP地址
 * @return IPv4/IPv6地址字符串（如："192.168.1.100"）
 * @note 返回空字符串表示未设置IP
 */
QString turnstile::deviceIP() const {
    return deviceIP_;
}

/**
 * @brief 获取设备通信端口号
 * @return TCP/UDP端口号（1-65535）
 * @note 返回0表示端口未配置
 */
quint16 turnstile::devicePort() const {
    return devicePort_;
}

/**
 * @brief 设置网络通信参数
 * @param ip IP地址（需验证格式）
 * @param port 端口号（0表示禁用端口）
 * @note 实际项目中应添加IP格式验证
 */
void turnstile::setNetworkConfig(const QString &ip, quint16 port) {
    deviceIP_ = ip;       // 保存IP地址（未来可添加QHostAddress验证）
    devicePort_ = port;   // 保存端口号
}

// ================= 视频配置访问方法 =================
/**
 * @brief 获取视频流IP地址
 * @return RTSP/RTP流媒体服务器地址
 */
QString turnstile::videoIP() const {
    return videoIP_;
}

/**
 * @brief 获取视频流端口号
 * @return 视频流服务端口
 */
quint16 turnstile::videoPort() const {
    return videoPort_;
}

/**
 * @brief 设置视频流配置
 * @param ip 视频服务器IP
 * @param port 视频服务器端口
 * @note 网络视频流通常使用RTSP协议（端口默认554）
 */
void turnstile::setVideoConfig(const QString &ip, quint16 port) {
    videoIP_ = ip;      // 视频流地址（如：摄像头IP）
    videoPort_ = port;  // 视频流服务端口
}

// ================= 备注信息访问方法 =================
/**
 * @brief 获取设备备注信息
 * @return 包含附加信息的字符串（如安装日期、维护记录等）
 */
QString turnstile::remark() const {
    return remark_;
}

/**
 * @brief 设置备注信息
 * @param remark 描述性文本（支持多行）
 * @note 用于存储非结构化设备元数据
 */
void turnstile::setRemark(const QString &remark) {
    remark_ = remark;  // 保存备注信息
}

// 设备编码方法实现
QString turnstile::deviceCode() const {
    return deviceCode_;
}

void turnstile::setDeviceCode(const QString &code) {
    deviceCode_ = code;
}

// ================= 天气信息访问方法 =================
/**
 * @brief 获取天气信息
 * @return 天气信息字符串
 */
QString turnstile::weather() const {
    return weather_;
}

/**
 * @brief 设置天气信息
 * @param weather 天气信息字符串
 */
void turnstile::setWeather(const QString &weather) {
    weather_ = weather;
}

// ================= 温度信息访问方法 =================
/**
 * @brief 获取温度信息
 * @return 温度信息字符串
 */
QString turnstile::temperature() const {
    return QString::number(temperature_);
}

/**
 * @brief 设置温度信息
 * @param temperature 温度信息字符串
 */
void turnstile::setTemperature(double temperature) {
    temperature_ = temperature;
}

/**
 * @brief 判断闸机是否处于关闭状态
 * @return 如果状态为"关闭"返回true，否则返回false
 */
bool turnstile::isClosed() const {
    return gateStatus_ == "off";
}
bool turnstile::isLightClosed() const {
    return lightStatus_ == "off";
}     // 灯是否关闭

// ================= 湿度信息访问方法 =================
/**
 * @brief 获取湿度信息
 * @return 湿度信息字符串
 */
QString turnstile::humidity() const {
    return QString::number(humidity_);
}

/**
 * @brief 设置湿度信息
 * @param humidity 湿度信息字符串
 */
void turnstile::setHumidity(double humidity) {
    humidity_ = humidity;
}

// ================= 风速信息访问方法 =================
/**
 * @brief 获取风速信息
 * @return 风速信息字符串
 */
QString turnstile::windSpeed() const {
    return QString::number(windSpeed_);
}

/**
 * @brief 设置风速信息
 * @param windSpeed 风速信息字符串
 */
void turnstile::setWindSpeed(double windSpeed) {
    windSpeed_ = windSpeed;
}

// ================= 风向信息访问方法 =================
/**
 * @brief 获取风向信息
 * @return 风向信息字符串
 */
QString turnstile::windDirection() const {
    return windDirection_;
}

/**
 * @brief 设置风向信息
 * @param windDirection 风向信息字符串
 */
void turnstile::setWindDirection(const QString &windDirection) {
    windDirection_ = windDirection;
}

// ================= 能见度信息访问方法 =================
/**
 * @brief 获取能见度信息
 * @return 能见度信息字符串
 */
QString turnstile::visibility() const {
    return QString::number(visibility_);
}

/**
 * @brief 设置能见度信息
 * @param visibility 能见度信息字符串
 */
void turnstile::setVisibility(int visibility) {
    visibility_ = visibility;
}

// ================= 降雨量信息访问方法 =================
/**
 * @brief 获取降雨量信息
 * @return 降雨量信息字符串
 */
QString turnstile::rainfall() const {
    return QString::number(rainfall_);
}

/**
 * @brief 设置降雨量信息
 * @param rainfall 降雨量信息字符串
 */
void turnstile::setRainfall(double rainfall) {
    rainfall_ = rainfall;
}

// ================= 门状态信息访问方法 =================
/**
 * @brief 获取门状态信息
 * @return 门状态信息字符串
 */
QString turnstile::gateStatus() const {
    return gateStatus_;
}

/**
 * @brief 设置门状态信息
 * @param gateStatus 门状态信息字符串
 */
void turnstile::setGateStatus(const QString &gateStatus) {
    gateStatus_ = gateStatus;
}

// ================= 灯状态信息访问方法 =================
/**
 * @brief 获取灯状态信息
 * @return 灯状态信息字符串
 */
QString turnstile::lightStatus() const {
    return lightStatus_;
}

/**
 * @brief 设置灯状态信息
 * @param lightStatus 灯状态信息字符串
 */
void turnstile::setLightStatus(const QString &lightStatus) {
    lightStatus_ = lightStatus;
}

// ================= 喇叭状态信息访问方法 =================
/**
 * @brief 获取喇叭状态信息
 * @return 喇叭状态信息字符串
 */
QString turnstile::speakerStatus() const {
    return speakerStatus_;
}

/**
 * @brief 设置喇叭状态信息
 * @param speakerStatus 喇叭状态信息字符串
 */
void turnstile::setSpeakerStatus(const QString &speakerStatus) {
    speakerStatus_ = speakerStatus;
}

// ================= 进入车信息访问方法 =================
/**
 * @brief 获取进入车信息，车流量
 * @return 进入车信息字符串
 */
QString turnstile::enterCar() const {
    return QString::number(enterCar_);
}

/**
 * @brief 设置进入车信息
 * @param enterCar 进入车信息字符串
 */
void turnstile::setEnterCar(int enterCar) {
    enterCar_ = enterCar;
}

// ================= 录入时间信息访问方法 =================
/**
 * @brief 获取录入时间信息
 * @return 录入时间信息字符串
 */
QString turnstile::logTime() const {
    return logTime_.toString("yyyy-MM-dd hh:mm:ss");
}

/**
 * @brief 设置录入时间信息
 * @param logTime 录入时间信息字符串
 */
void turnstile::setLogTime(const QDateTime &logTime) {
    logTime_ = logTime;
}

// 静态成员初始化
QMap<QString, turnstile*> turnstile::instances_;

// 清理所有实例
void turnstile::deleteAllInstances() {
    qDeleteAll(instances_);
    instances_.clear();
}

// 数据库加载方法实现,从数据库加载对象
QMap<QString, turnstile*> turnstile::loadFromDatabase() {
    database db;
    if(db.initDatabase()) {
        auto devices = db.getDevices();
        for(const auto& device : devices) {
            turnstile* ts = new turnstile();
            ts->setDeviceCode(device[0]);
            ts->setDeviceName(device[1]);
            QStringList geo = device[2].split(',');
            if(geo.count() == 2) { // 确保坐标信息完整
                // 使用toDouble()保留精度，而不是toInt()
                double yCoord = geo[0].toDouble();
                double xCoord = geo[1].toDouble();
                
                // 输出调试信息，检查坐标值
                qDebug() << "数据库加载设备：" << device[1] << "，原始坐标数据：" << device[2];
                qDebug() << "解析后的坐标：y=" << yCoord << "，x=" << xCoord;
                
                // 检查坐标是否有效
                if (yCoord != 0.0 || xCoord != 0.0) {
                    ts->setGeoLocation(yCoord, xCoord);
                } else {
                    qDebug() << "警告：设备" << device[1] << "的坐标为(0,0)，可能无效";
                }
            } else {
                qDebug() << "警告：设备" << device[1] << "的坐标信息不完整：" << device[2];
            }
            ts->setNetworkConfig(device[3], device[4].toUShort());// 网络配置
            ts->setVideoConfig(device[5], device[6].toUShort());// 视频配置
            ts->setRemark(device[7]);// 备注
            ts->setCreationTime(QDateTime::fromString(device[8], "yyyy-MM-dd hh:mm:ss"));// 创建时间
            ts->setWeather(device[9]);// 天气
            ts->setTemperature(device[10].toDouble());// 温度
            ts->setHumidity(device[11].toDouble());// 湿度
            ts->setWindSpeed(device[12].toDouble());// 风速
            ts->setWindDirection(device[13]);// 风向
            ts->setVisibility(device[14].toInt());// 能见度
            ts->setRainfall(device[15].toDouble());// 降雨量
            ts->setGateStatus(device[16]);// 闸门状态
            ts->setLightStatus(device[17]);// 灯光状态
            ts->setSpeakerStatus(device[18]);// 喇叭状态
            ts->setEnterCar(device[19].toInt());// 车流量信息
            ts->setLogTime(QDateTime::fromString(device[20], "yyyy-MM-dd hh:mm:ss"));// 录入时间
            
            instances_.insert("t_" + device[0], ts);

            //getGlobalMap().addMarker_ts(*ts);
        }
    }
    return instances_;
}

// 创建时间方法实现
QDateTime turnstile::creationTime() const {
    return creationTime_;
}

// 设置创建时间方法实现
void turnstile::setCreationTime(const QDateTime &time) {
    creationTime_ = time;
}
