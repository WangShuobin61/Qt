#include "map.h"
//#include "widget.h"
#include <QDebug>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>
#include "../member/database.h"

class Widget;

Map::Map(QWidget *parent) : QGraphicsView(parent) {
    // 确保在主线程中创建
    if (QThread::currentThread() != QApplication::instance()->thread()) {
        qWarning() << "Map类应该在主线程中创建！";
    }
    
    // 创建场景
    scene = new QGraphicsScene(this);
    scene->setItemIndexMethod(QGraphicsScene::NoIndex); // 对于动态场景优化性能
    setScene(scene);
    
    // 确保viewport正确初始化
    setViewport(new QWidget(this));
    viewport()->setAttribute(Qt::WA_StaticContents);
    
    qDebug() << "Map构造函数被调用，父窗口：" << parent;
    qDebug() << "场景已创建，视图端口：" << viewport();

    // 加载地图资源并验证
    QPixmap chinaMap;
    
    // 修复图片路径拼写错误：chaungshu -> changshu
    if(chinaMap.load(":/resources/map/changshu_202503.jpg")) {
        QGraphicsPixmapItem *mapItem = scene->addPixmap(chinaMap);
        scene->setSceneRect(mapItem->boundingRect());
        
        // 设置地图项在最底层
        mapItem->setZValue(0);
        
        this->centerOn(scene->sceneRect().center());  // 默认居中设置
        qDebug() << "地图加载完成，场景尺寸：" << scene->width() << "x" << scene->height();
        qDebug() << "场景矩形：" << scene->sceneRect();
        qDebug() << "地图项尺寸：" << mapItem->boundingRect().width() << "x" << mapItem->boundingRect().height();
    } else {
        qDebug() << "图片加载失败，请检查路径和资源文件";
        QGraphicsTextItem *errorText = scene->addText("地图加载失败");
        errorText->setDefaultTextColor(Qt::red);
        errorText->setPos(scene->width()/2 - 50, scene->height()/2 - 10);
    }

    // 启用鼠标追踪和其他视图设置
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setResizeAnchor(AnchorUnderMouse);
    // 优化渲染设置
    // setRenderHint(QPainter::Antialiasing, true);
    // setRenderHint(QPainter::SmoothPixmapTransform, true);
    // setRenderHint(QPainter::TextAntialiasing, true);
    // setViewportUpdateMode(FullViewportUpdate);
    // setOptimizationFlags(QGraphicsView::DontSavePainterState);
    // setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // 直接添加几个固定位置的标记点，用于测试显示
    if (!scene->sceneRect().isEmpty()) {
        // 从数据库中读取设备信息并添加标记点
        QList<int> deviceIds;
        QList<QString> deviceNames;
        QList<double> deviceXCoords;
        QList<double> deviceYCoords;
        
        // 创建数据库对象
        database db;
        if(db.initDatabase()) {
            qDebug() << "数据库初始化成功，开始读取设备信息...";
            
            // 获取所有设备信息
            auto devices = db.getDevices();
            qDebug() << "成功读取到" << devices.size() << "个设备信息";
            
            // 遍历设备信息，解析坐标并存储到数组中
            for(const auto& device : devices) {
                if(device.size() >= 3) { // 确保至少有前三列数据
                    QString id = device[0]; // 第一列：设备id
                    QString name = device[1]; // 第二列：设备名称
                    QString location = device[2]; // 第三列：设备位置坐标
                    
                    // 解析坐标（格式如500,400）
                    QStringList coords = location.split(',');
                    if(coords.count() == 2) {
                        double x = coords[0].toDouble();
                        double y = coords[1].toDouble();
                        
                        // 将信息存入数组
                        deviceIds.append(id.toInt());
                        deviceNames.append(name);
                        deviceXCoords.append(x);
                        deviceYCoords.append(y);
                        
                        qDebug() << "设备信息：ID=" << id << ", 名称=" << name << ", 坐标=(" << x << "," << y << ")";
                    }
                }
            }
            
            // 使用for循环遍历数组，添加标点
            qDebug() << "开始添加设备标记点，共" << deviceIds.size() << "个设备";
            for(int i = 0; i < deviceIds.size(); ++i) {
                this->addMarker_ts_direct(deviceXCoords[i], deviceYCoords[i], deviceNames[i], QString::number(deviceIds[i]), false);
            }
            qDebug() << "已从数据库成功添加" << deviceIds.size() << "个设备标记点";
        } else {
            qDebug() << "数据库初始化失败，无法读取设备信息";
        }
    }
    // 移除fitInView调用，让各页面自行控制地图缩放和中心点
    
    // 优化视图更新
    scene->update();
    
    qDebug() << "地图初始化完成，当前标记点数量：" << markers.size();
    qDebug() << "视图大小：" << this->size();
    qDebug() << "视图可见区域：" << this->viewport()->rect();

}

//鼠标滚轮事件
void Map::wheelEvent(QWheelEvent *event) {
    // 缩放控制
    double factor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scale(factor, factor);

}

// 重写鼠标点击事件
void Map::mousePressEvent(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        lastPanPoint = event->position();
        setCursor(Qt::ClosedHandCursor);
    }
    QGraphicsView::mousePressEvent(event);
}

// 重写鼠标移动事件
void Map::mouseMoveEvent(QMouseEvent *event) {
    if(event->buttons() & Qt::LeftButton) {
        QPointF delta = event->position() - lastPanPoint;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        lastPanPoint = event->position();
    }
    QGraphicsView::mouseMoveEvent(event);
}

QPointF Map::sceneToPixel(const QPointF &scenePos) const {
    // 使用Qt标准的坐标转换：场景坐标 -> 视图坐标
    // 注意：Qt中QGraphicsView已经处理了坐标系转换，我们直接返回场景坐标即可
    // 因为在QGraphicsScene中，项目的位置就是以场景坐标表示的
    return scenePos;
}


void Map::addMarker(const QPointF &position) {
    // 创建标记点
    // 先创建一个中心在原点的椭圆，然后通过setPos设置位置
    QGraphicsEllipseItem *marker = new QGraphicsEllipseItem(-5, -5, 10, 10, nullptr);
    marker->setBrush(Qt::green);
    marker->setPen(QPen(Qt::black, 1));
    
    // 直接使用场景坐标设置标记点位置
    marker->setPos(position);
    
    // 添加标记点到场景
    scene->addItem(marker);
    markers.append(marker);
    
    qDebug() << "添加自定义标记点，坐标：(" << position.x() << "," << position.y() << ")";
    
    // 优化视图更新
    scene->update();
}

// 直接通过坐标添加闸机标记点的方法
void Map::addMarker_ts_direct(double x, double y, const QString &deviceName, const QString &deviceCode, bool isTestMarker) {
    // 确保在主线程中执行
    if (QThread::currentThread() != QApplication::instance()->thread()) {
        qWarning() << "警告：addMarker_ts_direct方法应该在主线程中调用！";
    }
    if (isTestMarker) {
        qDebug() << "测试方法 - 尝试添加闸机标记点：" << deviceName << "(设备代码：" << deviceCode << ")";
        qDebug() << "测试坐标：x=" << x << ", y=" << y;
    } else {
        qDebug() << "尝试添加闸机标记点：" << deviceName << "(设备代码：" << deviceCode << ")";
        qDebug() << "坐标：x=" << x << ", y=" << y;
    }
    
    // 检查坐标是否为有效值（不是0,0）
    if (x == 0.0 && y == 0.0) {
        qDebug() << "警告：测试坐标为(0,0)，使用默认位置";
        // 使用一个默认的非零位置
        x = scene->sceneRect().width() * 0.5; // 场景宽度的50%
        y = scene->sceneRect().height() * 0.5; // 场景高度的50%
        qDebug() << "使用默认位置：x=" << x << ", y=" << y;
    }
    
    // 检查坐标是否在有效范围内，如果不在，调整到有效范围
    double sceneWidth = scene->sceneRect().width();
    double sceneHeight = scene->sceneRect().height();
    
    // 确保x在有效范围内
    if (x < 0 || x > sceneWidth) {
        x = qBound(0.0, x, sceneWidth);
        qDebug() << "调整x坐标到有效范围：x=" << x;
    }
    
    // 确保y在有效范围内
    if (y < 0 || y > sceneHeight) {
        y = qBound(0.0, y, sceneHeight);
        qDebug() << "调整y坐标到有效范围：y=" << y;
    }
    
    
    // 创建一个非常大且醒目的标记点
    const int markerSize = 60;  // 比普通标记点更大，确保可见
    
    // 先创建一个中心在原点的椭圆，然后通过setPos设置位置（与其他方法保持一致）
    // 修复整数除法在浮点上下文中的警告，使用浮点除法
    QGraphicsEllipseItem *marker = new QGraphicsEllipseItem(-static_cast<double>(markerSize)/2, -static_cast<double>(markerSize)/2, markerSize, markerSize, nullptr);
    
    // 根据是否是测试标记点选择不同的颜色
    if (isTestMarker) {
        // 测试标记点使用亮青色，与实际设备区分开
        marker->setBrush(QBrush(QColor(0, 255, 255), Qt::SolidPattern)); // 亮青色
        marker->setPen(QPen(Qt::red, 8));  // 粗红色边框
    } else {
        // 实际设备使用洋红色
        marker->setBrush(QBrush(Qt::magenta, Qt::SolidPattern)); // 洋红色
        marker->setPen(QPen(Qt::black, 6));  // 粗黑色边框
    }
    
    // 设置标记点的数据
    marker->setData(0, deviceCode);
    
    // 确保标记点在最上层
    marker->setZValue(300);
    // 直接使用场景坐标设置标记点位置
    marker->setPos(x, y);
    qDebug() << "测试方法 - 设置标记点位置：(" << x << "," << y << ")";
    
    // 添加标记点到场景
    scene->addItem(marker);
    markers.append(marker);
    
    qDebug() << "测试方法 - 标记点成功添加到场景，使用sceneToPixel转换后的位置";
    
    // 创建标记点标签，仅显示设备ID
    QString labelText = isTestMarker ? "[测试] " + deviceCode : deviceCode;
    QGraphicsTextItem *label = new QGraphicsTextItem(labelText, marker);
    // 修复整数除法在浮点上下文中的警告，使用浮点除法
    label->setPos(static_cast<double>(markerSize)/2 + 5, -static_cast<double>(markerSize)/4);
    
    // 根据是否是测试标记点设置不同的文字颜色
    label->setDefaultTextColor(isTestMarker ? Qt::red : Qt::black);
    label->setFont(QFont("Arial", 18, QFont::Bold));
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    label->setZValue(301);
    
    // 存储标记点和标签的对应关系
    markerLabelMap.append(qMakePair(marker, label));
    
    if (isTestMarker) {
        qDebug() << "测试方法 - 成功添加闸机标记点：" << deviceName << "，坐标：(" << x << "," << y << ")";
        qDebug() << "测试方法 - 当前场景中标记点数量：" << markers.size();
    } else {
        qDebug() << "成功添加闸机标记点：" << deviceName << "，坐标：(" << x << "," << y << ")";
        qDebug() << "当前场景中标记点数量：" << markers.size();
    }
    
    // 优化视图更新
    scene->update();
}

Map& getGlobalMap() {
    // 简单的单例实现，不进行额外的视图设置，让各页面自行控制
    static Map instance;
    return instance;
}
