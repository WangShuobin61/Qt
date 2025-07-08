#include "turnstile.h"
#include "database.h"
#include "map.h"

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
      latitude_(0.0),
      longitude_(0.0),
      deviceIP_(""),
      devicePort_(0),
      videoIP_(""),
      videoPort_(0),
      remark_(""),
      creationTime_(QDateTime::currentDateTime()) {}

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
double turnstile::latitude() const {
    return latitude_;
}

/**
 * @brief 获取x坐标
 * @return 当前经度值（-180~180度）
 * @note 0.0表示未设置有效位置
 */
double turnstile::longitude() const {
    return longitude_;
}

/**
 * @brief 设置地理坐标
 * @param lat // y轴，原点为图片左下角，向上为正
 * @param lng // x轴，原点为图片左下角，向右为正
 * @throw 可添加参数验证（如范围检查）
 */
void turnstile::setGeoLocation(double lat, double lng) {
    latitude_ = lat;   // y轴，原点为图片左下角，向上为正
    longitude_ = lng;  // x轴，原点为图片左下角，向右为正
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
            if(geo.count() == 2) {
                ts->setGeoLocation(geo[0].toInt(), geo[1].toInt());
            }
            ts->setNetworkConfig(device[3], device[4].toUShort());
            ts->setVideoConfig(device[5], device[6].toUShort());
            ts->setRemark(device[7]);
            instances_.insert("t_" + device[0], ts);
            //类的对象传递到map
            getGlobalMap().addMarker_ts(*ts);
        }
    }
    return instances_;
}

// 创建时间方法实现
QDateTime turnstile::creationTime() const {
    return creationTime_;
}

void turnstile::setCreationTime(const QDateTime &time) {
    creationTime_ = time;
}
